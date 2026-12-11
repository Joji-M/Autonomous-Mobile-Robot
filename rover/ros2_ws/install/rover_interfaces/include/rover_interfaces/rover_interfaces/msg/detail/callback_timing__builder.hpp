// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rover_interfaces:msg/CallbackTiming.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/callback_timing.hpp"


#ifndef ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__BUILDER_HPP_
#define ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rover_interfaces/msg/detail/callback_timing__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rover_interfaces
{

namespace msg
{

namespace builder
{

class Init_CallbackTiming_spin_max_us
{
public:
  explicit Init_CallbackTiming_spin_max_us(::rover_interfaces::msg::CallbackTiming & msg)
  : msg_(msg)
  {}
  ::rover_interfaces::msg::CallbackTiming spin_max_us(::rover_interfaces::msg::CallbackTiming::_spin_max_us_type arg)
  {
    msg_.spin_max_us = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rover_interfaces::msg::CallbackTiming msg_;
};

class Init_CallbackTiming_wheel_state_max_us
{
public:
  explicit Init_CallbackTiming_wheel_state_max_us(::rover_interfaces::msg::CallbackTiming & msg)
  : msg_(msg)
  {}
  Init_CallbackTiming_spin_max_us wheel_state_max_us(::rover_interfaces::msg::CallbackTiming::_wheel_state_max_us_type arg)
  {
    msg_.wheel_state_max_us = std::move(arg);
    return Init_CallbackTiming_spin_max_us(msg_);
  }

private:
  ::rover_interfaces::msg::CallbackTiming msg_;
};

class Init_CallbackTiming_encoder_max_us
{
public:
  explicit Init_CallbackTiming_encoder_max_us(::rover_interfaces::msg::CallbackTiming & msg)
  : msg_(msg)
  {}
  Init_CallbackTiming_wheel_state_max_us encoder_max_us(::rover_interfaces::msg::CallbackTiming::_encoder_max_us_type arg)
  {
    msg_.encoder_max_us = std::move(arg);
    return Init_CallbackTiming_wheel_state_max_us(msg_);
  }

private:
  ::rover_interfaces::msg::CallbackTiming msg_;
};

class Init_CallbackTiming_control_max_us
{
public:
  explicit Init_CallbackTiming_control_max_us(::rover_interfaces::msg::CallbackTiming & msg)
  : msg_(msg)
  {}
  Init_CallbackTiming_encoder_max_us control_max_us(::rover_interfaces::msg::CallbackTiming::_control_max_us_type arg)
  {
    msg_.control_max_us = std::move(arg);
    return Init_CallbackTiming_encoder_max_us(msg_);
  }

private:
  ::rover_interfaces::msg::CallbackTiming msg_;
};

class Init_CallbackTiming_imu_max_us
{
public:
  Init_CallbackTiming_imu_max_us()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_CallbackTiming_control_max_us imu_max_us(::rover_interfaces::msg::CallbackTiming::_imu_max_us_type arg)
  {
    msg_.imu_max_us = std::move(arg);
    return Init_CallbackTiming_control_max_us(msg_);
  }

private:
  ::rover_interfaces::msg::CallbackTiming msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rover_interfaces::msg::CallbackTiming>()
{
  return rover_interfaces::msg::builder::Init_CallbackTiming_imu_max_us();
}

}  // namespace rover_interfaces

#endif  // ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__BUILDER_HPP_
