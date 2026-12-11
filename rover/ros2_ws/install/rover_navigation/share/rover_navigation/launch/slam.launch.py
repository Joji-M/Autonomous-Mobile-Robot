from pathlib import Path

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource


def generate_launch_description() -> LaunchDescription:
    rover_navigation_share = Path(
        get_package_share_directory("rover_navigation")
    )

    slam_toolbox_share = Path(
        get_package_share_directory("slam_toolbox")
    )

    slam_config = (
        rover_navigation_share
        / "config"
        / "slam.yaml"
    )

    slam = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            str(
                slam_toolbox_share
                / "launch"
                / "online_async_launch.py"
            )
        ),
        launch_arguments={
            "use_sim_time": "false",
            "slam_params_file": str(slam_config),
        }.items(),
    )

    return LaunchDescription([
        slam,
    ])