# Localization and mapping

[Back to README](../README.md) · [Architecture](architecture.md)

The hardware path estimates planar motion by combining wheel-derived forward velocity/yaw rate with IMU gyro Z. SLAM Toolbox then uses LiDAR scans and the odometry transform for mapping. The configuration does not fuse absolute heading, accelerometer measurements, or wheel-derived position into the EKF.

![Wheel odometry and IMU fusion overview](diagrams/Rover_sensor_fusion.png)

The overview shows the sensor paths. The current EKF fuses the velocity components described below, not every field carried by those messages.

## Wheel odometry

[wheel_odometry_node.cpp](../rover/ros2_ws/src/rover_localization/src/wheel_odometry_node.cpp) subscribes to `/wheel_control_state`, not `/wheel_ticks`. Wheel speeds arrive in FL, FR, BL, BR order and in rad/s.

```text
v_left  = r*(omega_FL + omega_BL)/2
v_right = r*(omega_FR + omega_BR)/2
v_x     = (v_left + v_right)/2
w_z     = (v_right - v_left)/b
```

The node uses `r = 0.0425 m` and `b = 0.32 m`, matching the firmware. Averaging the wheels on each side supplies a single side-speed estimate, but does not reject a slipping wheel or model skid-steer slip.

The first message initializes timing. Later messages integrate `x`, `y`, and yaw with a forward-Euler step using the previous yaw. Wheel joint positions are separately integrated from individual angular velocities. The outputs are `/wheel/odom` (`odom` parent, `base_link` child) and `/joint_states`; the node does not broadcast an odometry transform.

Timing uses the host node's `now()` at receipt rather than `WheelControlState.stamp`. There is no explicit rejection of nonpositive or excessively large host-time intervals. Transport jitter, clock changes, and stale measurements can therefore affect integration. Firmware epoch synchronization at initialization does not remove this host-side timing limitation.

The node supplies fixed covariance values, including forward-velocity variance 0.02 and yaw-rate variance 0.1. These are configured weights, not accuracy measurements or covariances propagated from encoder noise.

## IMU acquisition and calibration

[imu.cpp](../rover/firmware/motor_controller/src/imu.cpp) implements BMI088 register access over I²C at 400 kHz, using accelerometer address `0x19` and gyroscope address `0x69`. The implementation configures/scales acceleration as ±3 g and angular rate as ±250 degrees/s, converting outputs to m/s² and rad/s.

Startup calibration attempts 500 samples with a 10 ms delay between samples and requires at least 250 successful samples. It assumes a stationary, level sensor with acceleration `(0, 0, +9.80665)` m/s² and zero angular velocity. It subtracts measured bias while retaining gravity in Z. The code applies no sensor-axis rotation, so mounting orientation must agree with `imu_link`.

Firmware publishes `/imu/data_raw` in `imu_link`, with an epoch timestamp and explicit covariance diagonals. The quaternion is an identity placeholder and `orientation_covariance[0] = -1` marks orientation as unavailable. Do not interpret that quaternion as a measured heading. IMU initialization/calibration failures do not prevent the main application from attempting micro-ROS startup; health reporting remains limited.

## EKF choices

[ekf.yaml](../rover/ros2_ws/src/rover_localization/config/ekf.yaml) configures `robot_localization` as follows:

| Setting | Source value / enabled input |
| --- | --- |
| Filter frequency | 50 Hz |
| Sensor timeout | 0.2 s |
| Motion model | `two_d_mode: true` |
| World / odometry frame | `odom` |
| Body frame | `base_link` |
| Wheel odometry fusion | Forward velocity `vx` and yaw rate `vyaw` only |
| IMU fusion | Gyro Z / yaw rate only |
| Transform publication | Enabled |
| Gravity removal | Disabled; acceleration is not fused |

Fusing wheel velocity without its integrated pose avoids presenting the same encoder information twice as separate observations. Excluding IMU orientation agrees with the firmware's lack of an orientation estimate. Excluding acceleration avoids integrating it into translation in this initial configuration. These are engineering implications of the settings, not claims of a proven optimal filter.

The [adaptive-fusion diagram](diagrams/Rover_sensor_fusion2.png) proposes changing encoder/IMU trust between straight motion and turning. That behavior is not implemented in the inspected source: wheel and IMU covariances are fixed and there is no motion-state switch.

Both wheels and gyro contribute yaw-rate observations. Their covariances determine their relative weighting; slip or gyro bias can still cause drift. The filter's standard filtered-odometry output is expected at `/odometry/filtered`, with no remapping in the launch. Actual output availability has not been checked live.

## Transform ownership

```mermaid
flowchart TD
    map -->|SLAM Toolbox| odom
    odom -->|EKF on hardware| base_link
    base_link -->|Fixed model joint| imu_link
    base_link -->|Fixed model joint| lidar_link
    base_link -->|Fixed model joint| chassis_link
    chassis_link -->|Wheel joint states| wheels[Four wheel links]
    chassis_link -->|Fixed model joint| battery_link
```

[localization.launch.py](../rover/ros2_ws/src/rover_localization/launch/localization.launch.py) includes the robot state publisher and starts wheel odometry and the EKF. Fixed sensor offsets come from [sensors.xacro](../rover/ros2_ws/src/rover_description/urdf/sensors.xacro). Moving wheel transforms use the odometry node's joint states.

The [historical Graphviz frame export](../rover/ros2_ws/frames_2026-08-05_16.08.11.gv) records `odom → base_link` and the model frames, but no `map` edge. It supports only that historical tree, not current SLAM operation or sustained transform rates. In simulation, Gazebo supplies `odom → base_link` instead of this hardware EKF path.

## LiDAR and mapping

The [LiDAR launch](../rover/ros2_ws/src/rover_sensors/launch/lidar.launch.py) starts `urg_node_driver`, names the frame `lidar_link`, and hardcodes serial port `/dev/ttyACM0` at 115200 baud. It constructs a path to [hokuyo.yaml](../rover/ros2_ws/src/rover_sensors/config/hokuyo.yaml) but never passes that file to the node. The YAML's `/dev/ttyACM1` and angle/skip/cluster settings therefore do not take effect through this launch.

The [mapping launch](../rover/ros2_ws/src/rover_navigation/launch/slam.launch.py) includes SLAM Toolbox's online asynchronous launch with wall-clock time. Its [configuration](../rover/ros2_ws/src/rover_navigation/config/slam.yaml) selects mapping mode, `/scan`, `map/odom/base_link` frames, 0.05 m map resolution, 2 s map updates, scan matching, and loop closing. Its 30 m maximum laser range is a configuration value; the physical LiDAR model and range have not been established.

A [simulation SLAM configuration](../rover/ros2_ws/src/rover_sim/config/slam.yaml) selects simulation time, but is not started by the simulation launch. The [SLAM image](../media/Rover_SLAM.png) shows a map, and the [Nav2/RViz screenshot](../media/Rover_Nav2.png) shows a map/costmap view alongside the robot. These are project-session assets, not a complete reproducible mapping/navigation configuration. No loadable map YAML paired with map data, Nav2 bring-up files, or navigation-result benchmarks were found in the inspected source.

## Verification still needed

Confirm live topic QoS, frame connectivity, time synchronization, sensor axes, calibration conditions, and device ports. Validate wheel radius/effective track width and covariance choices with repeatable motion trials and external reference measurements. The [IMU recording](../rover/data/test_data/rosbag/IMU_test) and other bags provide material for analysis, but they do not establish localization accuracy without that analysis and reference data.
