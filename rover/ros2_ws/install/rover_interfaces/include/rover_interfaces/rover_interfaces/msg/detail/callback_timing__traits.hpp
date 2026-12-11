// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from rover_interfaces:msg/CallbackTiming.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/callback_timing.hpp"


#ifndef ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__TRAITS_HPP_
#define ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "rover_interfaces/msg/detail/callback_timing__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace rover_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const CallbackTiming & msg,
  std::ostream & out)
{
  out << "{";
  // member: imu_max_us
  {
    out << "imu_max_us: ";
    rosidl_generator_traits::value_to_yaml(msg.imu_max_us, out);
    out << ", ";
  }

  // member: control_max_us
  {
    out << "control_max_us: ";
    rosidl_generator_traits::value_to_yaml(msg.control_max_us, out);
    out << ", ";
  }

  // member: encoder_max_us
  {
    out << "encoder_max_us: ";
    rosidl_generator_traits::value_to_yaml(msg.encoder_max_us, out);
    out << ", ";
  }

  // member: wheel_state_max_us
  {
    out << "wheel_state_max_us: ";
    rosidl_generator_traits::value_to_yaml(msg.wheel_state_max_us, out);
    out << ", ";
  }

  // member: spin_max_us
  {
    out << "spin_max_us: ";
    rosidl_generator_traits::value_to_yaml(msg.spin_max_us, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const CallbackTiming & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: imu_max_us
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "imu_max_us: ";
    rosidl_generator_traits::value_to_yaml(msg.imu_max_us, out);
    out << "\n";
  }

  // member: control_max_us
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "control_max_us: ";
    rosidl_generator_traits::value_to_yaml(msg.control_max_us, out);
    out << "\n";
  }

  // member: encoder_max_us
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "encoder_max_us: ";
    rosidl_generator_traits::value_to_yaml(msg.encoder_max_us, out);
    out << "\n";
  }

  // member: wheel_state_max_us
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "wheel_state_max_us: ";
    rosidl_generator_traits::value_to_yaml(msg.wheel_state_max_us, out);
    out << "\n";
  }

  // member: spin_max_us
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "spin_max_us: ";
    rosidl_generator_traits::value_to_yaml(msg.spin_max_us, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const CallbackTiming & msg, bool use_flow_style = false)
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
  const rover_interfaces::msg::CallbackTiming & msg,
  std::ostream & out, size_t indentation = 0)
{
  rover_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use rover_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const rover_interfaces::msg::CallbackTiming & msg)
{
  return rover_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<rover_interfaces::msg::CallbackTiming>()
{
  return "rover_interfaces::msg::CallbackTiming";
}

template<>
inline const char * name<rover_interfaces::msg::CallbackTiming>()
{
  return "rover_interfaces/msg/CallbackTiming";
}

template<>
struct has_fixed_size<rover_interfaces::msg::CallbackTiming>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<rover_interfaces::msg::CallbackTiming>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<rover_interfaces::msg::CallbackTiming>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__TRAITS_HPP_
