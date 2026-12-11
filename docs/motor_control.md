# Motor control

[Back to README](../README.md) · [Architecture](architecture.md)

The firmware combines differential-drive target generation, per-wheel encoder feedback, and a feedforward-plus-PI controller structure. **In this checkout, `kp` and `ki` are both zero.** The equations below explain the code's intended path, not a verified operational controller.

## From body motion to wheel targets

[velocities.cpp](../rover/firmware/motor_controller/src/velocities.cpp) reads forward velocity `v` in m/s and yaw rate `w` in rad/s from the command callback. For wheel radius `r = 0.0425 m` and track width `b = 0.32 m`:

```text
left linear speed  = v - w*b/2
right linear speed = v + w*b/2
left wheel speed   = (v - w*b/2)/r
right wheel speed  = (v + w*b/2)/r
```

Front and rear wheels on each side share a target. This represents the four-wheel skid-steer chassis with a differential-drive approximation; it does not explicitly model lateral scrub or terrain-dependent slip.

The nominal angular-speed cap is `0.85 × 19.628 = 16.6838 rad/s`. The code attempts to preserve the ratio between left and right targets when limiting them, which would preserve commanded curvature. However, it compares signed values against a positive threshold rather than comparing magnitudes. Reverse commands can bypass the cap, and ratio calculations can divide by zero. Treat this as an incomplete limiter, not a validated operating envelope.

## Encoder feedback

[encoder.cpp](../rover/firmware/motor_controller/src/encoder.cpp) attaches an interrupt on each C1 signal's `CHANGE` event, reads C2 for direction, and updates a signed count. It does not interrupt on both encoder channels. ISR writes and multi-wheel snapshots use an ESP32 critical section to avoid inconsistent shared-counter access.

| Wheel | Counts per revolution used in firmware | Feedforward coefficient |
| --- | --- | --- |
| Front left | 1243 | 12.407 |
| Front right | 1203 | 12.180 |
| Back left | 1233 | 11.655 |
| Back right | 1237 | 12.453 |

These are source constants, not independently verified encoder specifications or calibration results. Feedforward coefficients scale wheel speed in rad/s into PWM units.

Wheel velocity is `signed_delta_counts / counts_per_revolution × 2π / dt`. Right-wheel deltas are negated to normalize direction; the raw-tick publisher applies the same right-side sign convention. The first velocity update establishes a baseline. Updates with zero elapsed time or gaps greater than 100 ms reset the baseline and skip the control update, avoiding a velocity estimate across that interval.

The control timer requests 10 ms updates. Wheel-state telemetry and cumulative ticks each request 20 ms publication. Acquisition and publishing share the executor, so these are nominal schedules rather than measured timing guarantees.

## Actuation structure

[motor_driver.cpp](../rover/firmware/motor_controller/src/motor_driver.cpp) computes speed error from magnitudes:

```text
error = abs(target_speed) - abs(measured_speed)
PWM = kv*abs(target_speed) + kp*error + ki*integral
```

Using per-wheel feedforward constants allows each motor channel to have a different speed-to-duty relationship. The proportional and integral terms could correct tracking error, but their zero gains currently disable that contribution. Because error uses magnitudes, opposite-direction motion is not distinguished from correct-direction motion of the same speed.

The structure includes:

- A target-zero threshold of 0.001 rad/s; zero target clears that wheel's integral and writes its PWM output to zero.
- A stopped-speed threshold of 0.05 rad/s and a 35-PWM startup branch, intended to overcome starting friction.
- Conditional integration that freezes accumulation if the calculated output is saturated and the error would push it farther into saturation.
- A final PWM clamp to 0–255 and direction selection through AIN1/AIN2 before the wheel controller runs.

The constant `MAX_INTEGRAL_PWM = 50` is declared but not applied. The startup branch writes 35 PWM to the wheel channel until measured motion exceeds the stopped threshold. Each wheel has one PWM output and two direction signals: negative targets set AIN1 low/AIN2 high, positive targets reverse those levels, and zero targets set both low. `stopAllMotors()` sets all direction pins low and PWM outputs to zero; the shared standby pin remains high. The actual electrical braking mode depends on the installed driver.

## Command timeout and startup

The [micro-ROS interface](../rover/firmware/motor_controller/src/microros_interface.cpp) refreshes a timestamp on each `/cmd_vel` callback. After more than 500 ms without a command, its control callback zeros targets, calls the integral-reset helper, writes zero PWM, and refreshes measured velocity.

This timeout depends on the executor continuing to run; it is not an independent hardware watchdog. [main.cpp](../rover/firmware/motor_controller/src/main.cpp) initializes motors at zero output and halts if micro-ROS initialization fails. Runtime Agent reconnection and executor-error recovery are not implemented. The startup sequence calls encoder initialization twice.

## Current implementation gaps

Static inspection found the following limitations:

1. Both feedback gains are zero, so the PI terms do not correct tracking error in this revision.
2. `set_integrals(int value)` creates local variables instead of resetting the persistent wheel integrals, and ignores its argument.
3. Telemetry stores calculated PWM before the final clamp and uses a magnitude, even though the message comment describes a signed −255 to 255 range. It is not a reliable record of signed applied output as written.
4. Signed target limiting is incomplete, and skipping a control update does not itself write a new zero output.
5. Magnitude-based speed error cannot distinguish wrong-direction motion at the same speed; encoder signs and motor direction need physical verification.

These findings have not been repaired as part of documentation work. Firmware compilation and physical direction/stop tests have not been performed.

## Development evidence

The repository contains [encoder experiments](../rover/data/test_data/rosbag/Encoder_tests), [reverse-motion recordings](../rover/data/test_data/rosbag/reverse_test_july_27), and [PI-tuning recordings](../rover/data/test_data/rosbag/pi_tuning_jul29). File names describe experiment intent, not validated results or a mapping to this source revision.

[bag_to_csv_control_full.py](../rover/data/bag_to_csv_control_full.py) exports target, measured speed, error, and PWM for all four wheels. Its time column uses bag-record timestamps relative to the first selected message, rather than the embedded message stamp. Use that distinction when studying latency. No tracking-error, settling-time, or maximum-speed benchmark is claimed here.
