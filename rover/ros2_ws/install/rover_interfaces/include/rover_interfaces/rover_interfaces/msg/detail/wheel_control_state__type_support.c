// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from rover_interfaces:msg/WheelControlState.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "rover_interfaces/msg/detail/wheel_control_state__rosidl_typesupport_introspection_c.h"
#include "rover_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "rover_interfaces/msg/detail/wheel_control_state__functions.h"
#include "rover_interfaces/msg/detail/wheel_control_state__struct.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/time.h"
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  rover_interfaces__msg__WheelControlState__init(message_memory);
}

void rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_fini_function(void * message_memory)
{
  rover_interfaces__msg__WheelControlState__fini(message_memory);
}

size_t rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__size_function__WheelControlState__target_velocity(
  const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__target_velocity(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__target_velocity(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__fetch_function__WheelControlState__target_velocity(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__target_velocity(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__assign_function__WheelControlState__target_velocity(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__target_velocity(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

size_t rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__size_function__WheelControlState__measured_velocity(
  const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__measured_velocity(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__measured_velocity(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__fetch_function__WheelControlState__measured_velocity(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__measured_velocity(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__assign_function__WheelControlState__measured_velocity(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__measured_velocity(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

size_t rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__size_function__WheelControlState__velocity_error(
  const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__velocity_error(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__velocity_error(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__fetch_function__WheelControlState__velocity_error(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__velocity_error(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__assign_function__WheelControlState__velocity_error(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__velocity_error(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

size_t rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__size_function__WheelControlState__pwm(
  const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__pwm(
  const void * untyped_member, size_t index)
{
  const int16_t * member =
    (const int16_t *)(untyped_member);
  return &member[index];
}

void * rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__pwm(
  void * untyped_member, size_t index)
{
  int16_t * member =
    (int16_t *)(untyped_member);
  return &member[index];
}

void rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__fetch_function__WheelControlState__pwm(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const int16_t * item =
    ((const int16_t *)
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__pwm(untyped_member, index));
  int16_t * value =
    (int16_t *)(untyped_value);
  *value = *item;
}

void rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__assign_function__WheelControlState__pwm(
  void * untyped_member, size_t index, const void * untyped_value)
{
  int16_t * item =
    ((int16_t *)
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__pwm(untyped_member, index));
  const int16_t * value =
    (const int16_t *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_message_member_array[5] = {
  {
    "stamp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(rover_interfaces__msg__WheelControlState, stamp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "target_velocity",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(rover_interfaces__msg__WheelControlState, target_velocity),  // bytes offset in struct
    NULL,  // default value
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__size_function__WheelControlState__target_velocity,  // size() function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__target_velocity,  // get_const(index) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__target_velocity,  // get(index) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__fetch_function__WheelControlState__target_velocity,  // fetch(index, &value) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__assign_function__WheelControlState__target_velocity,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "measured_velocity",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(rover_interfaces__msg__WheelControlState, measured_velocity),  // bytes offset in struct
    NULL,  // default value
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__size_function__WheelControlState__measured_velocity,  // size() function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__measured_velocity,  // get_const(index) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__measured_velocity,  // get(index) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__fetch_function__WheelControlState__measured_velocity,  // fetch(index, &value) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__assign_function__WheelControlState__measured_velocity,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "velocity_error",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(rover_interfaces__msg__WheelControlState, velocity_error),  // bytes offset in struct
    NULL,  // default value
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__size_function__WheelControlState__velocity_error,  // size() function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__velocity_error,  // get_const(index) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__velocity_error,  // get(index) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__fetch_function__WheelControlState__velocity_error,  // fetch(index, &value) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__assign_function__WheelControlState__velocity_error,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "pwm",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(rover_interfaces__msg__WheelControlState, pwm),  // bytes offset in struct
    NULL,  // default value
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__size_function__WheelControlState__pwm,  // size() function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_const_function__WheelControlState__pwm,  // get_const(index) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__get_function__WheelControlState__pwm,  // get(index) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__fetch_function__WheelControlState__pwm,  // fetch(index, &value) function pointer
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__assign_function__WheelControlState__pwm,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_message_members = {
  "rover_interfaces__msg",  // message namespace
  "WheelControlState",  // message name
  5,  // number of fields
  sizeof(rover_interfaces__msg__WheelControlState),
  false,  // has_any_key_member_
  rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_message_member_array,  // message members
  rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_init_function,  // function to initialize message memory (memory has to be allocated)
  rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_message_type_support_handle = {
  0,
  &rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_message_members,
  get_message_typesupport_handle_function,
  &rover_interfaces__msg__WheelControlState__get_type_hash,
  &rover_interfaces__msg__WheelControlState__get_type_description,
  &rover_interfaces__msg__WheelControlState__get_type_description_sources,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_rover_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, rover_interfaces, msg, WheelControlState)() {
  rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, builtin_interfaces, msg, Time)();
  if (!rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_message_type_support_handle.typesupport_identifier) {
    rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &rover_interfaces__msg__WheelControlState__rosidl_typesupport_introspection_c__WheelControlState_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
