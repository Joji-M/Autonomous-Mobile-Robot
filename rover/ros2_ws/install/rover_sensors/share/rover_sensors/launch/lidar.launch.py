from pathlib import Path

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description() -> LaunchDescription:
    package_share = Path(
        get_package_share_directory("rover_sensors")
    )

    lidar_config = package_share / "config" / "hokuyo.yaml"

    lidar = Node(
        package="urg_node",
        executable="urg_node_driver",
        name="urg_node",
        parameters=[{
            "serial_port": "/dev/ttyACM0",
            "serial_baud": 115200,
            "laser_frame_id": "lidar_link",
        }],
        output="screen",
    )

    return LaunchDescription([
        lidar,
    ])