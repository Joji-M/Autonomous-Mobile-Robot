# Autonomous Mobile Robot

I developed this project during my internship at GODOT and am sharing it publicly with permission.

A four-wheel skid-steer robotics project connecting ESP32 motor and sensor firmware to ROS 2 odometry, sensor fusion, LiDAR mapping, and a Gazebo model. This repository includes the embedded implementation, seven ROS 2 packages, mechanical CAD, and recorded development experiments.

The engineering focus is the path from a body-velocity command to individual wheel motion, and from encoder/IMU measurements back to a usable robot state estimate. **This is a development checkout, not a verified turnkey autonomy stack.** The controller has remaining implementation gaps, and the navigation package provides SLAM configuration rather than a complete Nav2 system.

![Rover electronics and chassis](media/Rover_Hero.jpg)

[Project video](media/Rover_Vid.mp4) · [Gazebo screenshot](media/Rover_Gazebo.png) · [SLAM map image](media/Rover_SLAM.png) · [Nav2/RViz screenshot](media/Rover_Nav2.png)

These project assets document hardware and development sessions. Their exact source revision is not recorded; the photo’s motor-driver arrangement should not be assumed to match the checked-in firmware pinout.

## Explore the design

| Document | What it covers |
| --- | --- |
| [Architecture](docs/architecture.md) | Responsibilities, ROS interfaces, hardware/simulation paths, and integration boundaries |
| [Motor control](docs/motor_control.md) | Kinematics, encoder processing, feedforward/PI structure, timeout behavior, and implementation gaps |
| [Localization](docs/localization.md) | Wheel odometry, IMU calibration, EKF inputs, transforms, and SLAM |
| [Hardware](docs/hardware.md) | Verified board target, wiring constants, model dimensions, CAD, and missing hardware details |

## What is implemented

- ESP32-S3 Arduino firmware subscribes to `/cmd_vel` through serial micro-ROS, derives four wheel targets, and publishes encoder, wheel-control, and IMU telemetry.
- A C++ ROS 2 node computes wheel odometry and joint states from measured wheel speeds.
- `robot_localization` is configured to fuse wheel forward velocity and yaw rate with IMU gyro Z in a planar EKF.
- A Hokuyo/URG driver launch and SLAM Toolbox mapping configuration connect laser scans to the localization frame tree.
- Gazebo uses the same robot description with a differential-drive plugin, simulated LiDAR, and ROS/Gazebo bridges.

These statements describe source and configuration. Timer frequencies, speed limits, map resolution, and sensor ranges are configured values, not measured performance guarantees. No localization accuracy, navigation success rate, or battery endurance is established here.

## Repository layout

```text
cad/                         FreeCAD chassis and KiCad charging project files
rover/
  firmware/motor_controller/ PlatformIO firmware and embedded ROS interfaces
  ros2_ws/src/
    rover_interfaces/        Custom message definitions
    rover_control/           Incomplete command-publisher scaffold
    rover_description/       Xacro robot model and display launches
    rover_localization/      Wheel odometry and EKF configuration
    rover_sensors/           LiDAR launch and configuration
    rover_navigation/        SLAM Toolbox launch and configuration
    rover_sim/               Gazebo launch, world, and SLAM configuration
  data/                      Bag-to-CSV tools and recorded experiments
docs/                        Engineering documentation and PNG diagrams
media/                       Hardware photo, video, and development screenshots
```

## Build and bring-up status

The [PlatformIO configuration](rover/firmware/motor_controller/platformio.ini) targets `freenove_esp32_s3_wroom`, the Arduino framework, ROS 2 Jazzy micro-ROS, and serial transport at 115200 baud. Recorded IMU bag metadata also identifies Jazzy. The host operating system and exact dependency versions are not pinned.

Before attempting full bring-up, review these existing issues:

1. [motor_driver.cpp](rover/firmware/motor_controller/src/motor_driver.cpp) uses one PWM and two direction signals per motor. Both PI gains are currently zero, and the integral-reset helper does not reset persistent state. See [motor-control limitations](docs/motor_control.md#current-implementation-gaps).
2. [rover_description/CMakeLists.txt](rover/ros2_ws/src/rover_description/CMakeLists.txt) installs an `rviz` directory that is absent from this checkout.
3. Several package manifests omit runtime dependencies used by their launch files. Review dependencies including `xacro`, `robot_state_publisher`, `joint_state_publisher_gui`, `rviz2`, `robot_localization`, `urg_node`, `slam_toolbox`, and `ros_gz_bridge` as applicable; do not assume manifest-based dependency installation is sufficient.
4. The LiDAR launch uses `/dev/ttyACM0` directly and does not load the YAML file that specifies `/dev/ttyACM1`. Confirm device assignments before hardware bring-up.

After these issues are addressed and dependencies are available, the intended build entry points are:

```bash
# From the repository root, in a configured ROS 2 Jazzy environment:
cd rover/ros2_ws
colcon build --symlink-install
source install/setup.bash

# In a separate terminal, from the repository root:
cd rover/firmware/motor_controller
pio run -e freenove_esp32_s3_wroom
```

These commands are reference entry points, not a tested installation recipe. Flashing and host-side micro-ROS Agent provisioning are not automated by this repository. An Agent connected to the ESP32 serial device is required for hardware communication.

After a successful build and working hardware transport, the existing launch files separate bring-up into three terminals, each with the ROS workspace sourced:

```bash
ros2 launch rover_localization localization.launch.py
ros2 launch rover_sensors lidar.launch.py
ros2 launch rover_navigation slam.launch.py
```

Localization includes the robot state publisher, wheel-odometry node, and EKF. LiDAR and SLAM are separate. None of these starts an Agent or a command source. The `rover_control` scaffold has no registered executable or active publish timer.

For the separate simulation path:

```bash
ros2 launch rover_sim sim.launch.py
```

This starts Gazebo, model spawning, bridges, robot state publisher, and RViz. It does not start SLAM or the hardware EKF. Do not combine hardware and simulation odometry publishers without resolving frame ownership; see [architecture](docs/architecture.md).

## Evidence and assets

[Recorded experiments](rover/data/test_data/rosbag) include encoder checks, reverse-motion trials, PI-tuning runs, and IMU samples in MCAP and CSV formats. The [full control-state exporter](rover/data/bag_to_csv_control_full.py) and [IMU exporter](rover/data/bag_to_csv_imu.py) support further inspection. These recordings are historical evidence; they have not been tied to the current firmware revision or analyzed into benchmark results in this documentation pass.

The [saved frame graph](rover/ros2_ws/frames_2026-08-05_16.08.11.gv) records a prior transform tree. The [chassis CAD](cad/chassis/chassis_v1_2.FCStd) and [charging project files](cad/charging) are also preserved. The [architecture diagram](docs/diagrams/Rover_Arch.png), [sensor-fusion overview](docs/diagrams/Rover_sensor_fusion.png), and [adaptive-fusion concept](docs/diagrams/Rover_sensor_fusion2.png) accompany the media above. The adaptive concept is not implemented by the current fixed-covariance EKF configuration. Existing assets have been preserved.

## Verification scope

Documentation was checked against this checkout's source, launch/configuration files, message definitions, asset inventory, and selected recording metadata. Firmware/ROS builds, simulation, physical wiring, and live robot operation were not verified. Engineering explanations identify the implications of the implementation; they do not claim undocumented design history. Open issues and assumptions are recorded in the linked documents.

## License

See the root [Apache 2.0 license](LICENSE). Several ROS package manifests still contain placeholder license declarations.
