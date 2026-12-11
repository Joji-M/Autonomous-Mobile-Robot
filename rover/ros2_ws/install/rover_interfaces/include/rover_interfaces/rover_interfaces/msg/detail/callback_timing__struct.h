// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rover_interfaces:msg/CallbackTiming.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/callback_timing.h"


#ifndef ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__STRUCT_H_
#define ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/CallbackTiming in the package rover_interfaces.
typedef struct rover_interfaces__msg__CallbackTiming
{
  uint32_t imu_max_us;
  uint32_t control_max_us;
  uint32_t encoder_max_us;
  uint32_t wheel_state_max_us;
  uint32_t spin_max_us;
} rover_interfaces__msg__CallbackTiming;

// Struct for a sequence of rover_interfaces__msg__CallbackTiming.
typedef struct rover_interfaces__msg__CallbackTiming__Sequence
{
  rover_interfaces__msg__CallbackTiming * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rover_interfaces__msg__CallbackTiming__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__STRUCT_H_
