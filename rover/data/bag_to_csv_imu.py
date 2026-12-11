import csv
import sys

import rosbag2_py
from rclpy.serialization import deserialize_message
from sensor_msgs.msg import Imu


def main():
    if len(sys.argv) != 3:
        print("Usage: python3 bag_to_csv_imu.py <bag_folder> <output.csv>")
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

            "orientation_x",
            "orientation_y",
            "orientation_z",
            "orientation_w",

            "angular_velocity_x",
            "angular_velocity_y",
            "angular_velocity_z",

            "linear_acceleration_x",
            "linear_acceleration_y",
            "linear_acceleration_z",
        ])

        while reader.has_next():
            topic, serialized_data, timestamp = reader.read_next()

            if topic != "/imu/data_raw":
                continue

            msg = deserialize_message(serialized_data, Imu)

            if first_timestamp is None:
                first_timestamp = timestamp

            time = (timestamp - first_timestamp) / 1e9

            writer.writerow([
                time,

                msg.orientation.x,
                msg.orientation.y,
                msg.orientation.z,
                msg.orientation.w,

                msg.angular_velocity.x,
                msg.angular_velocity.y,
                msg.angular_velocity.z,

                msg.linear_acceleration.x,
                msg.linear_acceleration.y,
                msg.linear_acceleration.z,
            ])

    print("Finished writing CSV")


if __name__ == "__main__":
    main()