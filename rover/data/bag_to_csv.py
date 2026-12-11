import csv
import sys

import rosbag2_py
from rclpy.serialization import deserialize_message
from rover_interfaces.msg import WheelControlState


def main():

    if len(sys.argv) != 3:
        print("Usage: python3 bag_to_csv.py <bag_folder> <output.csv>")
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

    with open(output_path, "w", newline="") as csv_file:

        writer = csv.writer(csv_file)

        writer.writerow([
            "time",

            "vel_FL",
            "vel_FR",
            "vel_BL",
            "vel_BR",

            "avg_velocity",

            "pwm_FL",
            "pwm_FR",
            "pwm_BL",
            "pwm_BR",
        ])

        while reader.has_next():

            topic, serialized_data, timestamp = reader.read_next()

            if topic != "/wheel_control_state":
                continue

            msg = deserialize_message(
                serialized_data,
                WheelControlState,
            )

            if first_timestamp is None:
                first_timestamp = timestamp

            time = (timestamp - first_timestamp) / 1e9

            avg_velocity = sum(msg.measured_velocity) / 4.0

            writer.writerow([

                time,

                msg.measured_velocity[0],
                msg.measured_velocity[1],
                msg.measured_velocity[2],
                msg.measured_velocity[3],

                avg_velocity,

                msg.pwm[0],
                msg.pwm[1],
                msg.pwm[2],
                msg.pwm[3],
            ])

    print("Finished writing CSV")


if __name__ == "__main__":
    main()