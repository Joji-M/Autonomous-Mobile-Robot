# Hardware reference

[Back to README](../README.md) · [Motor control](motor_control.md)

This reference records hardware assumptions visible in firmware, launch files, and CAD/model assets. Pin assignments are software declarations, and model dimensions are model values; neither substitutes for inspection of the assembled robot. There is no complete bill of materials or electrical wiring schematic in this checkout.

## Components supported by repository evidence

| Subsystem | Evidence | What remains unverified |
| --- | --- | --- |
| Controller | [PlatformIO target](../rover/firmware/motor_controller/platformio.ini): Freenove ESP32-S3 WROOM, Arduino framework | Exact installed board revision and physical wiring |
| Drive | Four wheel channels with one PWM output, two direction signals, and two encoder inputs; shared standby | Motor/gearbox model, driver model, ratings, encoder electrical levels |
| IMU | [BMI088 initialization and register access](../rover/firmware/motor_controller/src/imu.cpp) | Exact breakout board, installed orientation, and electrical assembly |
| LiDAR | [URG driver launch](../rover/ros2_ws/src/rover_sensors/launch/lidar.launch.py) and Hokuyo-named configuration | Exact sensor model, physical range, and actual serial device |
| Host computer | ROS 2 source and launch files | Host model, operating-system image, and deployment setup |
| Chassis | [FreeCAD model](../cad/chassis/chassis_v1_2.FCStd) and Xacro geometry | As-built dimensions/materials and CAD-to-hardware revision match |
| Power/charging | Battery model and [KiCad charging projects](../cad/charging) | Battery chemistry/voltage/capacity, protection, regulators, and working charging hardware |

The charging directory contains transmitter and receiver `.kicad_pro` project files, but no `.kicad_sch` schematic or `.kicad_pcb` board file was found. Those project files alone do not establish a complete charging design or docking capability. The CAD file has been inventoried, not mechanically validated.

## Firmware pin map

Source: [hardware_pins.hpp](../rover/firmware/motor_controller/src/hardware_pins.hpp). Numbers below are GPIO constants used by the firmware, not connector positions.

| Wheel | PWM | AIN1 | AIN2 | Encoder C1 | Encoder C2 |
| --- | --- | --- | --- | --- | --- |
| Front left | 16 (`PWMB_FL`) | 17 | 18 | 8 | 9 |
| Front right | 4 (`PWMA_FR`) | 5 | 6 | 7 | 15 |
| Back left | 42 (`PWMB_BL`) | 41 | 40 | 39 | 38 |
| Back right | 10 (`PWMA_BR`) | 11 | 12 | 13 | 14 |

Shared standby (`STBY_pin`) is GPIO 21. IMU I²C uses SDA GPIO 1 and SCL GPIO 2 at 400 kHz. The accelerometer address is `0x19`; the gyroscope address is `0x69`. Encoder pins use `INPUT` without enabling internal pull-ups, and C1 interrupts on both edges. Confirm signal compatibility and the intended GPIO functions against the actual board and connected modules.

Motor initialization raises the shared standby pin. The stop routine sets all direction pins low and PWM outputs to zero without lowering standby. Positive targets use AIN1 high/AIN2 low; negative targets use the opposite levels. The repository does not establish whether stopping produces braking or coasting on the installed driver. See [implementation gaps](motor_control.md#current-implementation-gaps).

## Geometry and coordinate frames

| Quantity | Value represented in source | Source |
| --- | --- | --- |
| Wheel radius | 0.0425 m | [Wheel model](../rover/ros2_ws/src/rover_description/urdf/wheels.xacro), firmware, odometry |
| Wheel width | 0.033 m | Wheel model |
| Wheel centers, fore/aft | X = ±0.1325 m relative to chassis | Wheel model |
| Wheel centers, left/right | Y = ±0.1588 m relative to chassis | Wheel model |
| Model/Gazebo wheel separation | 0.3176 m | [Gazebo configuration](../rover/ros2_ws/src/rover_description/urdf/gazebo.xacro) |
| Firmware/odometry track width | 0.32 m | Velocity and odometry source |
| Chassis visual/collision box | 0.35 × 0.26 × 0.005 m | [Chassis model](../rover/ros2_ws/src/rover_description/urdf/chassis.xacro) |
| LiDAR position | (0.08773, 0, 0.2585) m relative to `base_link` | [Sensor model](../rover/ros2_ws/src/rover_description/urdf/sensors.xacro) |
| IMU position | (0.0095, 0, 0.1068) m relative to `base_link` | Sensor model |

Both sensor joints specify zero roll, pitch, and yaw. Firmware publishes IMU components directly without an axis remapping. Physical mounting must match these assumptions for fusion to be meaningful.

The 0.3176 m model separation and 0.32 m control/odometry track width are close but distinct. An effective skid-steer track width may require calibration, but there is no evidence here that this difference was deliberately calibrated. Likewise, model masses are simulation parameters rather than a verified measured bill of materials.

There are also model consistency gaps: the chassis inertia uses 0.05 m thickness while its visible/collision box uses 0.005 m, and the battery collision box is larger in X/Y than its visual box. These affect interpretation of the simulation; they have not been changed in this documentation pass.

## Connections and bring-up assumptions

The ESP32 uses USB CDC settings and serial micro-ROS at 115200 baud. It requires a host Agent, but this repository does not provide an Agent launch or fixed ESP32 device path. The LiDAR is a separate serial device: its current launch selects `/dev/ttyACM0`, while its unused YAML selects `/dev/ttyACM1`. Identify both devices rather than assuming enumeration order.

IMU startup calibration assumes the robot is stationary and the IMU is level with positive Z aligned to gravity's measured support acceleration. Motion during that interval can be absorbed into the estimated bias. Calibration and communication health need live checks before using measurements for localization.

## Missing information to complete the hardware record

A reproducible assembly guide still needs exact component models, connector/wire labels, power distribution and protection, voltage/current ratings, encoder resolution provenance, actual sensor mounts, and a dated as-built bill of materials. Physical stop behavior and command-loss handling also need verification with the real driver and controller.

The [hardware photo](../media/Rover_Hero.jpg) shows the assembled electronics, including a Freenove ESP32-S3 board and driver boards with RPWM/LPWM-style connector labels. That visible driver interface differs from the one-PWM/two-direction interface in this checkout. Treat the photo as an assembly reference from an unconfirmed revision, not a wiring guide for the pin table above. The [project video](../media/Rover_Vid.mp4) and [architecture diagrams](diagrams) are preserved as additional assets. A revision-matched electrical schematic is still needed.
