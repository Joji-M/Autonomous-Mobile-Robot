import bisect
import csv
import sys
from dataclasses import dataclass
from typing import List, Optional

import rosbag2_py
from rclpy.serialization import deserialize_message
from rover_interfaces.msg import WheelControlState, WheelEncoders


CONTROL_TOPIC = "/wheel_control_state"
TICKS_TOPIC = "/wheel_ticks"
NANOSECONDS_PER_SECOND = 1_000_000_000.0


@dataclass
class TickSample:
    timestamp_ns: int
    ticks: List[int]
    ticks_per_second: List[float]


@dataclass
class ControlSample:
    timestamp_ns: int
    measured_velocity: List[float]
    pwm: List[int]


def nearest_tick_sample(
    control_timestamp_ns: int,
    tick_timestamps: List[int],
    tick_samples: List[TickSample],
) -> Optional[TickSample]:
    """Return the wheel-tick sample nearest in time to a control sample."""
    if not tick_samples:
        return None

    insertion_index = bisect.bisect_left(
        tick_timestamps,
        control_timestamp_ns,
    )

    if insertion_index == 0:
        return tick_samples[0]

    if insertion_index == len(tick_samples):
        return tick_samples[-1]

    before = tick_samples[insertion_index - 1]
    after = tick_samples[insertion_index]

    before_difference = abs(
        control_timestamp_ns - before.timestamp_ns
    )
    after_difference = abs(
        after.timestamp_ns - control_timestamp_ns
    )

    if before_difference <= after_difference:
        return before

    return after


def main() -> None:
    if len(sys.argv) != 3:
        print(
            "Usage: python3 combined_bag_to_csv.py "
            "<bag_folder> <output.csv>"
        )
        sys.exit(1)

    bag_path = sys.argv[1]
    output_path = sys.argv[2]

    reader = rosbag2_py.SequentialReader()

    storage_options = rosbag2_py.StorageOptions(
        uri=bag_path,
        storage_id="mcap",
    )

    converter_options = rosbag2_py.ConverterOptions(
        input_serialization_format="cdr",
        output_serialization_format="cdr",
    )

    reader.open(storage_options, converter_options)

    control_samples: List[ControlSample] = []
    tick_samples: List[TickSample] = []

    first_bag_timestamp: Optional[int] = None
    previous_tick_timestamp: Optional[int] = None
    previous_ticks: Optional[List[int]] = None

    while reader.has_next():
        topic, serialized_data, timestamp = reader.read_next()

        if topic not in (CONTROL_TOPIC, TICKS_TOPIC):
            continue

        if first_bag_timestamp is None:
            first_bag_timestamp = timestamp

        if topic == CONTROL_TOPIC:
            msg = deserialize_message(
                serialized_data,
                WheelControlState,
            )

            control_samples.append(
                ControlSample(
                    timestamp_ns=timestamp,
                    measured_velocity=list(msg.measured_velocity),
                    pwm=list(msg.pwm),
                )
            )

        elif topic == TICKS_TOPIC:
            msg = deserialize_message(
                serialized_data,
                WheelEncoders,
            )

            current_ticks = [
                msg.front_left,
                msg.front_right,
                msg.back_left,
                msg.back_right,
            ]

            if (
                previous_tick_timestamp is None
                or previous_ticks is None
            ):
                ticks_per_second = [0.0, 0.0, 0.0, 0.0]
            else:
                dt = (
                    timestamp - previous_tick_timestamp
                ) / NANOSECONDS_PER_SECOND

                if dt <= 0.0:
                    ticks_per_second = [0.0, 0.0, 0.0, 0.0]
                else:
                    ticks_per_second = [
                        (
                            current_ticks[index]
                            - previous_ticks[index]
                        ) / dt
                        for index in range(4)
                    ]

            tick_samples.append(
                TickSample(
                    timestamp_ns=timestamp,
                    ticks=current_ticks,
                    ticks_per_second=ticks_per_second,
                )
            )

            previous_tick_timestamp = timestamp
            previous_ticks = current_ticks

    if first_bag_timestamp is None:
        print("No matching topic messages were found in the bag.")
        sys.exit(1)

    if not control_samples:
        print(f"No messages found on {CONTROL_TOPIC}.")
        sys.exit(1)

    if not tick_samples:
        print(f"No messages found on {TICKS_TOPIC}.")
        sys.exit(1)

    tick_timestamps = [
        sample.timestamp_ns
        for sample in tick_samples
    ]

    rows_written = 0

    with open(output_path, "w", newline="") as csv_file:
        writer = csv.writer(csv_file)

        writer.writerow([
            "time_seconds",
            "tick_time_seconds",
            "topic_time_difference_seconds",

            "vel_FL",
            "vel_FR",
            "vel_BL",
            "vel_BR",
            "avg_velocity",

            "pwm_FL",
            "pwm_FR",
            "pwm_BL",
            "pwm_BR",

            "ticks_FL",
            "ticks_FR",
            "ticks_BL",
            "ticks_BR",

            "ticks_per_second_FL",
            "ticks_per_second_FR",
            "ticks_per_second_BL",
            "ticks_per_second_BR",
        ])

        for control_sample in control_samples:
            tick_sample = nearest_tick_sample(
                control_sample.timestamp_ns,
                tick_timestamps,
                tick_samples,
            )

            if tick_sample is None:
                continue

            control_time_seconds = (
                control_sample.timestamp_ns
                - first_bag_timestamp
            ) / NANOSECONDS_PER_SECOND

            tick_time_seconds = (
                tick_sample.timestamp_ns
                - first_bag_timestamp
            ) / NANOSECONDS_PER_SECOND

            topic_time_difference_seconds = (
                tick_sample.timestamp_ns
                - control_sample.timestamp_ns
            ) / NANOSECONDS_PER_SECOND

            average_velocity = (
                sum(control_sample.measured_velocity) / 4.0
            )

            writer.writerow([
                control_time_seconds,
                tick_time_seconds,
                topic_time_difference_seconds,

                control_sample.measured_velocity[0],
                control_sample.measured_velocity[1],
                control_sample.measured_velocity[2],
                control_sample.measured_velocity[3],
                average_velocity,

                control_sample.pwm[0],
                control_sample.pwm[1],
                control_sample.pwm[2],
                control_sample.pwm[3],

                tick_sample.ticks[0],
                tick_sample.ticks[1],
                tick_sample.ticks[2],
                tick_sample.ticks[3],

                tick_sample.ticks_per_second[0],
                tick_sample.ticks_per_second[1],
                tick_sample.ticks_per_second[2],
                tick_sample.ticks_per_second[3],
            ])

            rows_written += 1

    print(
        f"Wrote {rows_written} combined rows to {output_path}"
    )
    print(
        f"Control samples: {len(control_samples)}, "
        f"tick samples: {len(tick_samples)}"
    )


if __name__ == "__main__":
    main()