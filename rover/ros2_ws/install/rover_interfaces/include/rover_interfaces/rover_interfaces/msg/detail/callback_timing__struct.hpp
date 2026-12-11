// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from rover_interfaces:msg/CallbackTiming.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/callback_timing.hpp"


#ifndef ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__STRUCT_HPP_
#define ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__rover_interfaces__msg__CallbackTiming __attribute__((deprecated))
#else
# define DEPRECATED__rover_interfaces__msg__CallbackTiming __declspec(deprecated)
#endif

namespace rover_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct CallbackTiming_
{
  using Type = CallbackTiming_<ContainerAllocator>;

  explicit CallbackTiming_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->imu_max_us = 0ul;
      this->control_max_us = 0ul;
      this->encoder_max_us = 0ul;
      this->wheel_state_max_us = 0ul;
      this->spin_max_us = 0ul;
    }
  }

  explicit CallbackTiming_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->imu_max_us = 0ul;
      this->control_max_us = 0ul;
      this->encoder_max_us = 0ul;
      this->wheel_state_max_us = 0ul;
      this->spin_max_us = 0ul;
    }
  }

  // field types and members
  using _imu_max_us_type =
    uint32_t;
  _imu_max_us_type imu_max_us;
  using _control_max_us_type =
    uint32_t;
  _control_max_us_type control_max_us;
  using _encoder_max_us_type =
    uint32_t;
  _encoder_max_us_type encoder_max_us;
  using _wheel_state_max_us_type =
    uint32_t;
  _wheel_state_max_us_type wheel_state_max_us;
  using _spin_max_us_type =
    uint32_t;
  _spin_max_us_type spin_max_us;

  // setters for named parameter idiom
  Type & set__imu_max_us(
    const uint32_t & _arg)
  {
    this->imu_max_us = _arg;
    return *this;
  }
  Type & set__control_max_us(
    const uint32_t & _arg)
  {
    this->control_max_us = _arg;
    return *this;
  }
  Type & set__encoder_max_us(
    const uint32_t & _arg)
  {
    this->encoder_max_us = _arg;
    return *this;
  }
  Type & set__wheel_state_max_us(
    const uint32_t & _arg)
  {
    this->wheel_state_max_us = _arg;
    return *this;
  }
  Type & set__spin_max_us(
    const uint32_t & _arg)
  {
    this->spin_max_us = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    rover_interfaces::msg::CallbackTiming_<ContainerAllocator> *;
  using ConstRawPtr =
    const rover_interfaces::msg::CallbackTiming_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<rover_interfaces::msg::CallbackTiming_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<rover_interfaces::msg::CallbackTiming_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      rover_interfaces::msg::CallbackTiming_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<rover_interfaces::msg::CallbackTiming_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      rover_interfaces::msg::CallbackTiming_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<rover_interfaces::msg::CallbackTiming_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<rover_interfaces::msg::CallbackTiming_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<rover_interfaces::msg::CallbackTiming_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__rover_interfaces__msg__CallbackTiming
    std::shared_ptr<rover_interfaces::msg::CallbackTiming_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__rover_interfaces__msg__CallbackTiming
    std::shared_ptr<rover_interfaces::msg::CallbackTiming_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const CallbackTiming_ & other) const
  {
    if (this->imu_max_us != other.imu_max_us) {
      return false;
    }
    if (this->control_max_us != other.control_max_us) {
      return false;
    }
    if (this->encoder_max_us != other.encoder_max_us) {
      return false;
    }
    if (this->wheel_state_max_us != other.wheel_state_max_us) {
      return false;
    }
    if (this->spin_max_us != other.spin_max_us) {
      return false;
    }
    return true;
  }
  bool operator!=(const CallbackTiming_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct CallbackTiming_

// alias to use template instance with default allocator
using CallbackTiming =
  rover_interfaces::msg::CallbackTiming_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace rover_interfaces

#endif  // ROVER_INTERFACES__MSG__DETAIL__CALLBACK_TIMING__STRUCT_HPP_
