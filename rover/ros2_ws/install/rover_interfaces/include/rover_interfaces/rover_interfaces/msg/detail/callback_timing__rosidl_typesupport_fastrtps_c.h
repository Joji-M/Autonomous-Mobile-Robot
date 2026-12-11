// generated from rosidl_typesupport_fastrtps_c/resource/idl__rosidl_typesupport_fastrtps_c.h.em
// with input from rover_interfaces:msg/CallbackTiming.idl
// generated code does not contain a copyright notice
#ifndef ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
#define ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_


#include <stddef.h>
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "rover_interfaces/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "rover_interfaces/msg/detail/callback_timing__struct.h"
#include "fastcdr/Cdr.h"

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rover_interfaces
bool cdr_serialize_rover_interfaces__msg__CallbackTiming(
  const rover_interfaces__msg__CallbackTiming * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rover_interfaces
bool cdr_deserialize_rover_interfaces__msg__CallbackTiming(
  eprosima::fastcdr::Cdr &,
  rover_interfaces__msg__CallbackTiming * ros_message);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rover_interfaces
size_t get_serialized_size_rover_interfaces__msg__CallbackTiming(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rover_interfaces
size_t max_serialized_size_rover_interfaces__msg__CallbackTiming(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rover_interfaces
bool cdr_serialize_key_rover_interfaces__msg__CallbackTiming(
  const rover_interfaces__msg__CallbackTiming * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rover_interfaces
size_t get_serialized_size_key_rover_interfaces__msg__CallbackTiming(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rover_interfaces
size_t max_serialized_size_key_rover_interfaces__msg__CallbackTiming(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rover_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, rover_interfaces, msg, CallbackTiming)();

#ifdef __cplusplus
}
#endif

#endif  // ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
