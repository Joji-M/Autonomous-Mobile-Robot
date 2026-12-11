// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from rover_interfaces:msg/WheelControlState.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/wheel_control_state.hpp"


#ifndef ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__TRAITS_HPP_
#define ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "rover_interfaces/msg/detail/wheel_control_state__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__traits.hpp"

namespace rover_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const WheelControlState & msg,
  std::ostream & out)
{
  out << "{";
  // member: stamp
  {
    out << "stamp: ";
    to_flow_style_yaml(msg.stamp, out);
    out << ", ";
  }

  // member: target_velocity
  {
    if (msg.target_velocity.size() == 0) {
      out << "target_velocity: []";
    } else {
      out << "target_velocity: [";
      size_t pending_items = msg.target_velocity.size();
      for (auto item : msg.target_velocity) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: measured_velocity
  {
    if (msg.measured_velocity.size() == 0) {
      out << "measured_velocity: []";
    } else {
      out << "measured_velocity: [";
      size_t pending_items = msg.measured_velocity.size();
      for (auto item : msg.measured_velocity) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: velocity_error
  {
    if (msg.velocity_error.size() == 0) {
      out << "velocity_error: []";
    } else {
      out << "velocity_error: [";
      size_t pending_items = msg.velocity_error.size();
      for (auto item : msg.velocity_error) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: pwm
  {
    if (msg.pwm.size() == 0) {
      out << "pwm: []";
    } else {
      out << "pwm: [";
      size_t pending_items = msg.pwm.size();
      for (auto item : msg.pwm) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const WheelControlState & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: stamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "stamp:\n";
    to_block_style_yaml(msg.stamp, out, indentation + 2);
  }

  // member: target_velocity
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.target_velocity.size() == 0) {
      out << "target_velocity: []\n";
    } else {
      out << "target_velocity:\n";
      for (auto item : msg.target_velocity) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: measured_velocity
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.measured_velocity.size() == 0) {
      out << "measured_velocity: []\n";
    } else {
      out << "measured_velocity:\n";
      for (auto item : msg.measured_velocity) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: velocity_error
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.velocity_error.size() == 0) {
      out << "velocity_error: []\n";
    } else {
      out << "velocity_error:\n";
      for (auto item : msg.velocity_error) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: pwm
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.pwm.size() == 0) {
      out << "pwm: []\n";
    } else {
      out << "pwm:\n";
      for (auto item : msg.pwm) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const WheelControlState & msg, bool use_flow_style = false)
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
  const rover_interfaces::msg::WheelControlState & msg,
  std::ostream & out, size_t indentation = 0)
{
  rover_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use rover_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const rover_interfaces::msg::WheelControlState & msg)
{
  return rover_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<rover_interfaces::msg::WheelControlState>()
{
  return "rover_interfaces::msg::WheelControlState";
}

template<>
inline const char * name<rover_interfaces::msg::WheelControlState>()
{
  return "rover_interfaces/msg/WheelControlState";
}

template<>
struct has_fixed_size<rover_interfaces::msg::WheelControlState>
  : std::integral_constant<bool, has_fixed_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct has_bounded_size<rover_interfaces::msg::WheelControlState>
  : std::integral_constant<bool, has_bounded_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct is_message<rover_interfaces::msg::WheelControlState>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__TRAITS_HPP_
