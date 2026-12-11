// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rover_interfaces:msg/WheelEncoders.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/wheel_encoders.hpp"


#ifndef ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__BUILDER_HPP_
#define ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rover_interfaces/msg/detail/wheel_encoders__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rover_interfaces
{

namespace msg
{

namespace builder
{

class Init_WheelEncoders_back_right
{
public:
  explicit Init_WheelEncoders_back_right(::rover_interfaces::msg::WheelEncoders & msg)
  : msg_(msg)
  {}
  ::rover_interfaces::msg::WheelEncoders back_right(::rover_interfaces::msg::WheelEncoders::_back_right_type arg)
  {
    msg_.back_right = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rover_interfaces::msg::WheelEncoders msg_;
};

class Init_WheelEncoders_back_left
{
public:
  explicit Init_WheelEncoders_back_left(::rover_interfaces::msg::WheelEncoders & msg)
  : msg_(msg)
  {}
  Init_WheelEncoders_back_right back_left(::rover_interfaces::msg::WheelEncoders::_back_left_type arg)
  {
    msg_.back_left = std::move(arg);
    return Init_WheelEncoders_back_right(msg_);
  }

private:
  ::rover_interfaces::msg::WheelEncoders msg_;
};

class Init_WheelEncoders_front_right
{
public:
  explicit Init_WheelEncoders_front_right(::rover_interfaces::msg::WheelEncoders & msg)
  : msg_(msg)
  {}
  Init_WheelEncoders_back_left front_right(::rover_interfaces::msg::WheelEncoders::_front_right_type arg)
  {
    msg_.front_right = std::move(arg);
    return Init_WheelEncoders_back_left(msg_);
  }

private:
  ::rover_interfaces::msg::WheelEncoders msg_;
};

class Init_WheelEncoders_front_left
{
public:
  Init_WheelEncoders_front_left()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_WheelEncoders_front_right front_left(::rover_interfaces::msg::WheelEncoders::_front_left_type arg)
  {
    msg_.front_left = std::move(arg);
    return Init_WheelEncoders_front_right(msg_);
  }

private:
  ::rover_interfaces::msg::WheelEncoders msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rover_interfaces::msg::WheelEncoders>()
{
  return rover_interfaces::msg::builder::Init_WheelEncoders_front_left();
}

}  // namespace rover_interfaces

#endif  // ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__BUILDER_HPP_
