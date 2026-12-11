from pathlib import Path

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
import xacro


def generate_launch_description() -> LaunchDescription:
    rover_sim_share = Path(
        get_package_share_directory("rover_sim")
    )

    rover_description_share = Path(
        get_package_share_directory("rover_description")
    )

    ros_gz_sim_share = Path(
        get_package_share_directory("ros_gz_sim")
    )

    world_file = rover_sim_share / "worlds" / "empty_world.sdf"
    xacro_file = (
        rover_description_share
        / "urdf"
        / "rover.urdf.xacro"
    )

    robot_description = xacro.process_file(
        str(xacro_file)
    ).toxml()

    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            str(
                ros_gz_sim_share
                / "launch"
                / "gz_sim.launch.py"
            )
        ),
        launch_arguments={
            "gz_args": f"-r -v 4 {world_file}",
        }.items(),
    )

    robot_state_publisher = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        parameters=[{
            "robot_description": robot_description,
            "use_sim_time": True,
        }],
        output="screen",
    )
    spawn_rover = Node(
        package="ros_gz_sim",
        executable="create",
        arguments=[
            "-name", "rover",
            "-topic", "robot_description",
            "-x", "0.0",
            "-y", "0.0",
            "-z", "0.15",
        ],
        output="screen",
    )

    simulation_bridge = Node(
        package="ros_gz_bridge",
        executable="parameter_bridge",
        arguments=[
            #ros -> gazebo
            "/cmd_vel@geometry_msgs/msg/Twist@gz.msgs.Twist",

            #gazebo -> ros
            "/scan@sensor_msgs/msg/LaserScan@gz.msgs.LaserScan",
            "/clock@rosgraph_msgs/msg/Clock@gz.msgs.Clock",
            "/odom@nav_msgs/msg/Odometry@gz.msgs.Odometry",
            "/tf@tf2_msgs/msg/TFMessage@gz.msgs.Pose_V",
            (
                "/world/empty_world/model/rover/joint_state"
                "@sensor_msgs/msg/JointState@gz.msgs.Model"
            ),
        ],
        remappings=[
            (
                "/world/empty_world/model/rover/joint_state",
                "/joint_states",
            ),
        ],
        output="screen",
    )

    rviz = Node(
        package="rviz2",
        executable="rviz2",
        parameters=[{"use_sim_time": True}],
        output="screen",
    )

    return LaunchDescription([
        gazebo,
        robot_state_publisher,
        spawn_rover,
        simulation_bridge,
        rviz,
    ])