// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rover_interfaces:msg/WheelControlState.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/wheel_control_state.hpp"


#ifndef ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__BUILDER_HPP_
#define ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rover_interfaces/msg/detail/wheel_control_state__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rover_interfaces
{

namespace msg
{

namespace builder
{

class Init_WheelControlState_pwm
{
public:
  explicit Init_WheelControlState_pwm(::rover_interfaces::msg::WheelControlState & msg)
  : msg_(msg)
  {}
  ::rover_interfaces::msg::WheelControlState pwm(::rover_interfaces::msg::WheelControlState::_pwm_type arg)
  {
    msg_.pwm = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rover_interfaces::msg::WheelControlState msg_;
};

class Init_WheelControlState_velocity_error
{
public:
  explicit Init_WheelControlState_velocity_error(::rover_interfaces::msg::WheelControlState & msg)
  : msg_(msg)
  {}
  Init_WheelControlState_pwm velocity_error(::rover_interfaces::msg::WheelControlState::_velocity_error_type arg)
  {
    msg_.velocity_error = std::move(arg);
    return Init_WheelControlState_pwm(msg_);
  }

private:
  ::rover_interfaces::msg::WheelControlState msg_;
};

class Init_WheelControlState_measured_velocity
{
public:
  explicit Init_WheelControlState_measured_velocity(::rover_interfaces::msg::WheelControlState & msg)
  : msg_(msg)
  {}
  Init_WheelControlState_velocity_error measured_velocity(::rover_interfaces::msg::WheelControlState::_measured_velocity_type arg)
  {
    msg_.measured_velocity = std::move(arg);
    return Init_WheelControlState_velocity_error(msg_);
  }

private:
  ::rover_interfaces::msg::WheelControlState msg_;
};

class Init_WheelControlState_target_velocity
{
public:
  explicit Init_WheelControlState_target_velocity(::rover_interfaces::msg::WheelControlState & msg)
  : msg_(msg)
  {}
  Init_WheelControlState_measured_velocity target_velocity(::rover_interfaces::msg::WheelControlState::_target_velocity_type arg)
  {
    msg_.target_velocity = std::move(arg);
    return Init_WheelControlState_measured_velocity(msg_);
  }

private:
  ::rover_interfaces::msg::WheelControlState msg_;
};

class Init_WheelControlState_stamp
{
public:
  Init_WheelControlState_stamp()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_WheelControlState_target_velocity stamp(::rover_interfaces::msg::WheelControlState::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return Init_WheelControlState_target_velocity(msg_);
  }

private:
  ::rover_interfaces::msg::WheelControlState msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rover_interfaces::msg::WheelControlState>()
{
  return rover_interfaces::msg::builder::Init_WheelControlState_stamp();
}

}  // namespace rover_interfaces

#endif  // ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__BUILDER_HPP_
