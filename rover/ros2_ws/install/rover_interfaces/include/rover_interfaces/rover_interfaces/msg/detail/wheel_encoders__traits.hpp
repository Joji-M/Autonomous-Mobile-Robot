// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from rover_interfaces:msg/WheelEncoders.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/wheel_encoders.hpp"


#ifndef ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__TRAITS_HPP_
#define ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "rover_interfaces/msg/detail/wheel_encoders__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace rover_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const WheelEncoders & msg,
  std::ostream & out)
{
  out << "{";
  // member: front_left
  {
    out << "front_left: ";
    rosidl_generator_traits::value_to_yaml(msg.front_left, out);
    out << ", ";
  }

  // member: front_right
  {
    out << "front_right: ";
    rosidl_generator_traits::value_to_yaml(msg.front_right, out);
    out << ", ";
  }

  // member: back_left
  {
    out << "back_left: ";
    rosidl_generator_traits::value_to_yaml(msg.back_left, out);
    out << ", ";
  }

  // member: back_right
  {
    out << "back_right: ";
    rosidl_generator_traits::value_to_yaml(msg.back_right, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const WheelEncoders & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: front_left
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "front_left: ";
    rosidl_generator_traits::value_to_yaml(msg.front_left, out);
    out << "\n";
  }

  // member: front_right
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "front_right: ";
    rosidl_generator_traits::value_to_yaml(msg.front_right, out);
    out << "\n";
  }

  // member: back_left
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "back_left: ";
    rosidl_generator_traits::value_to_yaml(msg.back_left, out);
    out << "\n";
  }

  // member: back_right
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "back_right: ";
    rosidl_generator_traits::value_to_yaml(msg.back_right, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const WheelEncoders & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace rover_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use rover_interfaces::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const rover_interfaces::msg::WheelEncoders & msg,
  std::ostream & out, size_t indentation = 0)
{
  rover_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use rover_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const rover_interfaces::msg::WheelEncoders & msg)
{
  return rover_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<rover_interfaces::msg::WheelEncoders>()
{
  return "rover_interfaces::msg::WheelEncoders";
}

template<>
inline const char * name<rover_interfaces::msg::WheelEncoders>()
{
  return "rover_interfaces/msg/WheelEncoders";
}

template<>
struct has_fixed_size<rover_interfaces::msg::WheelEncoders>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<rover_interfaces::msg::WheelEncoders>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<rover_interfaces::msg::WheelEncoders>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__TRAITS_HPP_
