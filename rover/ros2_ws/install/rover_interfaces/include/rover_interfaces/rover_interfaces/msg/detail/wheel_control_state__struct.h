// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rover_interfaces:msg/WheelControlState.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/wheel_control_state.h"


#ifndef ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__STRUCT_H_
#define ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"

/// Struct defined in msg/WheelControlState in the package rover_interfaces.
/**
  * WheelControlState.msg
  *
  * Wheel order:
  * [0] Front Left
  * [1] Front Right
  * [2] Back Left
  * [3] Back Right
 */
typedef struct rover_interfaces__msg__WheelControlState
{
  builtin_interfaces__msg__Time stamp;
  /// rad/s
  float target_velocity[4];
  /// rad/s
  float measured_velocity[4];
  /// rad/s
  float velocity_error[4];
  /// -255 to 255
  int16_t pwm[4];
} rover_interfaces__msg__WheelControlState;

// Struct for a sequence of rover_interfaces__msg__WheelControlState.
typedef struct rover_interfaces__msg__WheelControlState__Sequence
{
  rover_interfaces__msg__WheelControlState * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rover_interfaces__msg__WheelControlState__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__STRUCT_H_
