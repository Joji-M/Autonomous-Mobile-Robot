// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from rover_interfaces:msg/WheelControlState.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "rover_interfaces/msg/detail/wheel_control_state__functions.h"
#include "rover_interfaces/msg/detail/wheel_control_state__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace rover_interfaces
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void WheelControlState_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) rover_interfaces::msg::WheelControlState(_init);
}

void WheelControlState_fini_function(void * message_memory)
{
  auto typed_message = static_cast<rover_interfaces::msg::WheelControlState *>(message_memory);
  typed_message->~WheelControlState();
}

size_t size_function__WheelControlState__target_velocity(const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * get_const_function__WheelControlState__target_velocity(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void * get_function__WheelControlState__target_velocity(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void fetch_function__WheelControlState__target_velocity(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__WheelControlState__target_velocity(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__WheelControlState__target_velocity(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__WheelControlState__target_velocity(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

size_t size_function__WheelControlState__measured_velocity(const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * get_const_function__WheelControlState__measured_velocity(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void * get_function__WheelControlState__measured_velocity(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void fetch_function__WheelControlState__measured_velocity(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__WheelControlState__measured_velocity(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__WheelControlState__measured_velocity(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__WheelControlState__measured_velocity(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

size_t size_function__WheelControlState__velocity_error(const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * get_const_function__WheelControlState__velocity_error(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void * get_function__WheelControlState__velocity_error(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void fetch_function__WheelControlState__velocity_error(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__WheelControlState__velocity_error(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__WheelControlState__velocity_error(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__WheelControlState__velocity_error(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

size_t size_function__WheelControlState__pwm(const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * get_const_function__WheelControlState__pwm(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<int16_t, 4> *>(untyped_member);
  return &member[index];
}

void * get_function__WheelControlState__pwm(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<int16_t, 4> *>(untyped_member);
  return &member[index];
}

void fetch_function__WheelControlState__pwm(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const int16_t *>(
    get_const_function__WheelControlState__pwm(untyped_member, index));
  auto & value = *reinterpret_cast<int16_t *>(untyped_value);
  value = item;
}

void assign_function__WheelControlState__pwm(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<int16_t *>(
    get_function__WheelControlState__pwm(untyped_member, index));
  const auto & value = *reinterpret_cast<const int16_t *>(untyped_value);
  item = value;
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember WheelControlState_message_member_array[5] = {
  {
    "stamp",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<builtin_interfaces::msg::Time>(),  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(rover_interfaces::msg::WheelControlState, stamp),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "target_velocity",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(rover_interfaces::msg::WheelControlState, target_velocity),  // bytes offset in struct
    nullptr,  // default value
    size_function__WheelControlState__target_velocity,  // size() function pointer
    get_const_function__WheelControlState__target_velocity,  // get_const(index) function pointer
    get_function__WheelControlState__target_velocity,  // get(index) function pointer
    fetch_function__WheelControlState__target_velocity,  // fetch(index, &value) function pointer
    assign_function__WheelControlState__target_velocity,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "measured_velocity",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(rover_interfaces::msg::WheelControlState, measured_velocity),  // bytes offset in struct
    nullptr,  // default value
    size_function__WheelControlState__measured_velocity,  // size() function pointer
    get_const_function__WheelControlState__measured_velocity,  // get_const(index) function pointer
    get_function__WheelControlState__measured_velocity,  // get(index) function pointer
    fetch_function__WheelControlState__measured_velocity,  // fetch(index, &value) function pointer
    assign_function__WheelControlState__measured_velocity,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "velocity_error",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(rover_interfaces::msg::WheelControlState, velocity_error),  // bytes offset in struct
    nullptr,  // default value
    size_function__WheelControlState__velocity_error,  // size() function pointer
    get_const_function__WheelControlState__velocity_error,  // get_const(index) function pointer
    get_function__WheelControlState__velocity_error,  // get(index) function pointer
    fetch_function__WheelControlState__velocity_error,  // fetch(index, &value) function pointer
    assign_function__WheelControlState__velocity_error,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "pwm",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(rover_interfaces::msg::WheelControlState, pwm),  // bytes offset in struct
    nullptr,  // default value
    size_function__WheelControlState__pwm,  // size() function pointer
    get_const_function__WheelControlState__pwm,  // get_const(index) function pointer
    get_function__WheelControlState__pwm,  // get(index) function pointer
    fetch_function__WheelControlState__pwm,  // fetch(index, &value) function pointer
    assign_function__WheelControlState__pwm,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers WheelControlState_message_members = {
  "rover_interfaces::msg",  // message namespace
  "WheelControlState",  // message name
  5,  // number of fields
  sizeof(rover_interfaces::msg::WheelControlState),
  false,  // has_any_key_member_
  WheelControlState_message_member_array,  // message members
  WheelControlState_init_function,  // function to initialize message memory (memory has to be allocated)
  WheelControlState_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t WheelControlState_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &WheelControlState_message_members,
  get_message_typesupport_handle_function,
  &rover_interfaces__msg__WheelControlState__get_type_hash,
  &rover_interfaces__msg__WheelControlState__get_type_description,
  &rover_interfaces__msg__WheelControlState__get_type_description_sources,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace rover_interfaces


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<rover_interfaces::msg::WheelControlState>()
{
  return &::rover_interfaces::msg::rosidl_typesupport_introspection_cpp::WheelControlState_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, rover_interfaces, msg, WheelControlState)() {
  return &::rover_interfaces::msg::rosidl_typesupport_introspection_cpp::WheelControlState_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
