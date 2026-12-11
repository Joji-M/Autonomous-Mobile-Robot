// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rover_interfaces:msg/WheelEncoders.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/wheel_encoders.h"


#ifndef ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__STRUCT_H_
#define ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/WheelEncoders in the package rover_interfaces.
typedef struct rover_interfaces__msg__WheelEncoders
{
  int32_t front_left;
  int32_t front_right;
  int32_t back_left;
  int32_t back_right;
} rover_interfaces__msg__WheelEncoders;

// Struct for a sequence of rover_interfaces__msg__WheelEncoders.
typedef struct rover_interfaces__msg__WheelEncoders__Sequence
{
  rover_interfaces__msg__WheelEncoders * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rover_interfaces__msg__WheelEncoders__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__STRUCT_H_
