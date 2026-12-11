import csv
import sys

import rosbag2_py
from rclpy.serialization import deserialize_message
from rover_interfaces.msg import WheelControlState


def main():
    if len(sys.argv) != 3:
        print("Usage: python3 bag_to_csv_control_full.py <bag_folder> <output.csv>")
        sys.exit(1)

    bag_path = sys.argv[1]
    output_path = sys.argv[2]

    reader = rosbag2_py.SequentialReader()
    storage_options = rosbag2_py.StorageOptions(uri=bag_path, storage_id="mcap")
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
            "target_FL", "target_FR", "target_BL", "target_BR",
            "measured_FL", "measured_FR", "measured_BL", "measured_BR",
            "error_FL", "error_FR", "error_BL", "error_BR",
            "pwm_FL", "pwm_FR", "pwm_BL", "pwm_BR",
        ])

        while reader.has_next():
            topic, serialized_data, timestamp = reader.read_next()

            if topic != "/wheel_control_state":
                continue

            msg = deserialize_message(serialized_data, WheelControlState)

            if first_timestamp is None:
                first_timestamp = timestamp

            time = (timestamp - first_timestamp) / 1e9

            writer.writerow([
                time,
                *msg.target_velocity,
                *msg.measured_velocity,
                *msg.velocity_error,
                *msg.pwm,
            ])

    print("Finished writing CSV")


if __name__ == "__main__":
    main()
