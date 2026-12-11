# System architecture

[Back to README](../README.md)

The rover separates embedded wheel/sensor work from host-side state estimation and mapping. The ESP32 receives body-velocity commands and owns encoder sampling, wheel actuation, and IMU acquisition. ROS 2 converts telemetry into odometry, fuses sensor inputs, publishes the robot model, and runs LiDAR mapping.

This division keeps wheel updates local to the controller while allowing ROS tools to inspect custom telemetry. It does not establish hard real-time behavior: motor and sensor callbacks share the micro-ROS executor and serial connection.

## Project architecture diagram

![Embedded control and ROS 2 architecture](diagrams/Rover_Arch.png)

This project diagram includes the intended command/navigation source and feedforward-plus-PI structure. The current gains are zero, and a complete navigation command source is not supplied in this checkout. The connection map below focuses on the configured interfaces.

## Hardware data flow

```mermaid
flowchart LR
    C[External command source] -->|/cmd_vel| E[ESP32 / micro-ROS Agent]
    E --> M[Four motor channels]
    W[Wheel encoders] --> E
    I[BMI088 IMU] --> E
    E -->|/wheel_control_state| O[Wheel odometry node]
    O -->|/wheel/odom| K[Planar EKF]
    E -->|/imu/data_raw| K
    O -->|/joint_states| R[Robot state publisher]
    U[Xacro robot model] --> R
    K --> T[odom to base_link]
    L[URG LiDAR driver] -->|/scan| S[SLAM Toolbox]
    T --> S
    R --> S
    S --> G[Map and map to odom]
```

The Agent and external command source are integration requirements, not processes started by the supplied hardware launch files. The diagram describes configured connections rather than a verified live deployment.

## Interfaces

The firmware's [micro-ROS interface](../rover/firmware/motor_controller/src/microros_interface.cpp) defines the following endpoints. Periods are requested timer intervals; effective rates depend on callback execution and transport.

| Topic | Type | Producer → consumer | Configured behavior |
| --- | --- | --- | --- |
| `/cmd_vel` | `geometry_msgs/msg/Twist` | External source → firmware | Uses `linear.x` and `angular.z`; 500 ms command timeout |
| `/wheel_ticks` | `rover_interfaces/msg/WheelEncoders` | Firmware → diagnostics/recording | 20 ms timer; cumulative signed counts; no timestamp |
| `/wheel_control_state` | `rover_interfaces/msg/WheelControlState` | Firmware → wheel odometry | 20 ms timer; FL, FR, BL, BR ordering |
| `/imu/data_raw` | `sensor_msgs/msg/Imu` | Firmware → EKF | 10 ms timer; `imu_link`; calibrated gyro and acceleration, no orientation estimate |
| `/wheel/odom` | `nav_msgs/msg/Odometry` | Wheel odometry → EKF | Published after the first wheel-state message |
| `/joint_states` | `sensor_msgs/msg/JointState` | Wheel odometry → robot state publisher | Integrated wheel positions and measured velocities |
| `/scan` | `sensor_msgs/msg/LaserScan` | LiDAR driver → SLAM | Expected scan topic in mapping configuration |

Firmware telemetry publishers use best-effort QoS. The wheel-odometry subscriber uses `SensorDataQoS`. Custom message definitions live in [the ROS package](../rover/ros2_ws/src/rover_interfaces/msg) and [the firmware's extra package](../rover/firmware/motor_controller/extra_packages/rover_interfaces/msg); keep both copies synchronized when interfaces change. A `CallbackTiming` message exists, but the diagnostics implementation is commented out and is not an active timing publisher.

## Responsibilities and launch boundaries

| Package | Responsibility | Entry point |
| --- | --- | --- |
| `rover_interfaces` | Shared telemetry schemas | Message generation at build time |
| `rover_control` | Unfinished command-source scaffold | No console script registered |
| `rover_description` | Geometry, fixed sensor transforms, wheel joints | [robot_description.launch.py](../rover/ros2_ws/src/rover_description/launch/robot_description.launch.py); [display.launch.py](../rover/ros2_ws/src/rover_description/launch/display.launch.py) adds GUI joints and RViz |
| `rover_localization` | Wheel odometry and EKF | [localization.launch.py](../rover/ros2_ws/src/rover_localization/launch/localization.launch.py), includes robot description |
| `rover_sensors` | Physical LiDAR driver | [lidar.launch.py](../rover/ros2_ws/src/rover_sensors/launch/lidar.launch.py) |
| `rover_navigation` | Online asynchronous mapping | [slam.launch.py](../rover/ros2_ws/src/rover_navigation/launch/slam.launch.py) |
| `rover_sim` | Gazebo world, model spawn, bridges, RViz | [sim.launch.py](../rover/ros2_ws/src/rover_sim/launch/sim.launch.py) |

Mapping is not a complete autonomous-navigation pipeline. There is no supplied Nav2 planner/controller configuration, navigation bring-up, or autonomous mission implementation. The command-publisher scaffold defines a 0.5 m/s message, but has no timer calling its publish method and no registered executable; it is not a working teleoperation interface.

## Simulation is a separate execution path

The [Gazebo model plugins](../rover/ros2_ws/src/rover_description/urdf/gazebo.xacro) supply differential-drive motion, `/odom`, the `odom → base_link` transform, simulated scans, and joint states. The launch bridges `/cmd_vel`, `/scan`, `/clock`, `/odom`, `/tf`, and the model's joint-state topic. It does not emulate the firmware's `/wheel_control_state` or IMU path.

The shared Xacro keeps geometry and frame names aligned, but simulator motion bypasses encoder processing and motor-driver code. A successful simulation would not validate the embedded controller. Simulation wheel separation is 0.3176 m, while firmware and hardware odometry use 0.32 m.

Do not start the hardware localization launch alongside the simulator as a default recipe: both paths would attempt to own robot state and odometry transforms, and the hardware odometry node would still need its custom telemetry. A simulation SLAM YAML exists, but `sim.launch.py` does not load it; the hardware SLAM launch explicitly selects wall-clock time.

## Integration gaps

- There is no combined hardware bring-up or Agent lifecycle/reconnection manager.
- Firmware initialization failure stops motors and halts. Executor errors are not acted on, and the command timeout runs inside the executor rather than an independent watchdog.
- LiDAR port selection conflicts between launch and unused YAML.
- Missing runtime dependency declarations and the missing `rviz` installation directory prevent treating this as a reproducible clean-install recipe.
- The controller has zero PI gains and remaining reset/limiting issues; see [motor control](motor_control.md). Firmware compilation has not been verified.

These are documentation findings. Source files and launch behavior have not been changed.
