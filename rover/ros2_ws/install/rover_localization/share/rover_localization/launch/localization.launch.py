from pathlib import Path

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description() -> LaunchDescription:
    use_sim_time = LaunchConfiguration("use_sim_time")

    rover_description_share = Path(
        get_package_share_directory("rover_description")
    )

    rover_localization_share = Path(
        get_package_share_directory("rover_localization")
    )

    description_launch_file = (
        rover_description_share
        / "launch"
        / "robot_description.launch.py"
    )

    ekf_config_file = (
        rover_localization_share
        / "config"
        / "ekf.yaml"
    )

    declare_use_sim_time = DeclareLaunchArgument(
        "use_sim_time",
        default_value="false",
        description="Use Gazebo simulation clock when true",
    )

    # Publishes fixed robot transforms from the URDF:
    # base_link -> imu_link, lidar_link, chassis_link, etc.
    robot_description = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            str(description_launch_file)
        ),
        launch_arguments={
            "use_sim_time": use_sim_time,
        }.items(),
    )

    # Converts measured wheel velocities into raw wheel odometry.
    wheel_odometry = Node(
        package="rover_localization",
        executable="wheel_odometry_node",
        name="wheel_odometry_node",
        output="screen",
        parameters=[{
            "use_sim_time": use_sim_time,
        }],
    )

    # Fuses /wheel/odom and /imu/data_raw.
    ekf = Node(
        package="robot_localization",
        executable="ekf_node",
        name="ekf_filter_node",
        output="screen",
        parameters=[
            str(ekf_config_file),
            {
                "use_sim_time": use_sim_time,
            },
        ],
    )

    return LaunchDescription([
        declare_use_sim_time,
        robot_description,
        wheel_odometry,
        ekf,
    ])