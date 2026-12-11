// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from rover_interfaces:msg/WheelControlState.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/wheel_control_state.hpp"


#ifndef ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__STRUCT_HPP_
#define ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__rover_interfaces__msg__WheelControlState __attribute__((deprecated))
#else
# define DEPRECATED__rover_interfaces__msg__WheelControlState __declspec(deprecated)
#endif

namespace rover_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct WheelControlState_
{
  using Type = WheelControlState_<ContainerAllocator>;

  explicit WheelControlState_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<float, 4>::iterator, float>(this->target_velocity.begin(), this->target_velocity.end(), 0.0f);
      std::fill<typename std::array<float, 4>::iterator, float>(this->measured_velocity.begin(), this->measured_velocity.end(), 0.0f);
      std::fill<typename std::array<float, 4>::iterator, float>(this->velocity_error.begin(), this->velocity_error.end(), 0.0f);
      std::fill<typename std::array<int16_t, 4>::iterator, int16_t>(this->pwm.begin(), this->pwm.end(), 0);
    }
  }

  explicit WheelControlState_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init),
    target_velocity(_alloc),
    measured_velocity(_alloc),
    velocity_error(_alloc),
    pwm(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<float, 4>::iterator, float>(this->target_velocity.begin(), this->target_velocity.end(), 0.0f);
      std::fill<typename std::array<float, 4>::iterator, float>(this->measured_velocity.begin(), this->measured_velocity.end(), 0.0f);
      std::fill<typename std::array<float, 4>::iterator, float>(this->velocity_error.begin(), this->velocity_error.end(), 0.0f);
      std::fill<typename std::array<int16_t, 4>::iterator, int16_t>(this->pwm.begin(), this->pwm.end(), 0);
    }
  }

  // field types and members
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;
  using _target_velocity_type =
    std::array<float, 4>;
  _target_velocity_type target_velocity;
  using _measured_velocity_type =
    std::array<float, 4>;
  _measured_velocity_type measured_velocity;
  using _velocity_error_type =
    std::array<float, 4>;
  _velocity_error_type velocity_error;
  using _pwm_type =
    std::array<int16_t, 4>;
  _pwm_type pwm;

  // setters for named parameter idiom
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }
  Type & set__target_velocity(
    const std::array<float, 4> & _arg)
  {
    this->target_velocity = _arg;
    return *this;
  }
  Type & set__measured_velocity(
    const std::array<float, 4> & _arg)
  {
    this->measured_velocity = _arg;
    return *this;
  }
  Type & set__velocity_error(
    const std::array<float, 4> & _arg)
  {
    this->velocity_error = _arg;
    return *this;
  }
  Type & set__pwm(
    const std::array<int16_t, 4> & _arg)
  {
    this->pwm = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    rover_interfaces::msg::WheelControlState_<ContainerAllocator> *;
  using ConstRawPtr =
    const rover_interfaces::msg::WheelControlState_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<rover_interfaces::msg::WheelControlState_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<rover_interfaces::msg::WheelControlState_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      rover_interfaces::msg::WheelControlState_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<rover_interfaces::msg::WheelControlState_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      rover_interfaces::msg::WheelControlState_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<rover_interfaces::msg::WheelControlState_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<rover_interfaces::msg::WheelControlState_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<rover_interfaces::msg::WheelControlState_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__rover_interfaces__msg__WheelControlState
    std::shared_ptr<rover_interfaces::msg::WheelControlState_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__rover_interfaces__msg__WheelControlState
    std::shared_ptr<rover_interfaces::msg::WheelControlState_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const WheelControlState_ & other) const
  {
    if (this->stamp != other.stamp) {
      return false;
    }
    if (this->target_velocity != other.target_velocity) {
      return false;
    }
    if (this->measured_velocity != other.measured_velocity) {
      return false;
    }
    if (this->velocity_error != other.velocity_error) {
      return false;
    }
    if (this->pwm != other.pwm) {
      return false;
    }
    return true;
  }
  bool operator!=(const WheelControlState_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct WheelControlState_

// alias to use template instance with default allocator
using WheelControlState =
  rover_interfaces::msg::WheelControlState_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace rover_interfaces

#endif  // ROVER_INTERFACES__MSG__DETAIL__WHEEL_CONTROL_STATE__STRUCT_HPP_
