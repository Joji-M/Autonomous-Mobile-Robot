import csv
import sys

import rosbag2_py
from rclpy.serialization import deserialize_message
from rover_interfaces.msg import WheelEncoders


def main() -> None:
    if len(sys.argv) != 3:
        print(
            "Usage: python3 wheel_ticks_to_csv.py "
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

    first_timestamp = None
    previous_timestamp = None
    previous_ticks = None
    rows_written = 0

    with open(output_path, "w", newline="") as csv_file:
        writer = csv.writer(csv_file)

        writer.writerow([
            "time_seconds",

            "ticks_FL",
            "ticks_FR",
            "ticks_BL",
            "ticks_BR",

            "ticks_per_second_FL",
            "ticks_per_second_FR",
            "ticks_per_second_BL",
            "ticks_per_second_BR",
        ])

        while reader.has_next():
            topic, serialized_data, timestamp = reader.read_next()

            if topic != "/wheel_ticks":
                continue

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

            if first_timestamp is None:
                first_timestamp = timestamp

            time_seconds = (
                timestamp - first_timestamp
            ) / 1_000_000_000.0

            if previous_timestamp is None:
                ticks_per_second = [0.0, 0.0, 0.0, 0.0]
            else:
                dt = (
                    timestamp - previous_timestamp
                ) / 1_000_000_000.0

                if dt <= 0.0:
                    ticks_per_second = [0.0, 0.0, 0.0, 0.0]
                else:
                    ticks_per_second = [
                        (
                            current_ticks[i]
                            - previous_ticks[i]
                        ) / dt
                        for i in range(4)
                    ]

            writer.writerow([
                time_seconds,

                current_ticks[0],
                current_ticks[1],
                current_ticks[2],
                current_ticks[3],

                ticks_per_second[0],
                ticks_per_second[1],
                ticks_per_second[2],
                ticks_per_second[3],
            ])

            previous_timestamp = timestamp
            previous_ticks = current_ticks
            rows_written += 1

    print(f"Wrote {rows_written} rows to {output_path}")


if __name__ == "__main__":
    main()