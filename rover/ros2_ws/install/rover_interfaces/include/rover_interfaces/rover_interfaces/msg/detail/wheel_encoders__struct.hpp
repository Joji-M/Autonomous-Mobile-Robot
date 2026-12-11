// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from rover_interfaces:msg/WheelEncoders.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "rover_interfaces/msg/wheel_encoders.hpp"


#ifndef ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__STRUCT_HPP_
#define ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__rover_interfaces__msg__WheelEncoders __attribute__((deprecated))
#else
# define DEPRECATED__rover_interfaces__msg__WheelEncoders __declspec(deprecated)
#endif

namespace rover_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct WheelEncoders_
{
  using Type = WheelEncoders_<ContainerAllocator>;

  explicit WheelEncoders_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->front_left = 0l;
      this->front_right = 0l;
      this->back_left = 0l;
      this->back_right = 0l;
    }
  }

  explicit WheelEncoders_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->front_left = 0l;
      this->front_right = 0l;
      this->back_left = 0l;
      this->back_right = 0l;
    }
  }

  // field types and members
  using _front_left_type =
    int32_t;
  _front_left_type front_left;
  using _front_right_type =
    int32_t;
  _front_right_type front_right;
  using _back_left_type =
    int32_t;
  _back_left_type back_left;
  using _back_right_type =
    int32_t;
  _back_right_type back_right;

  // setters for named parameter idiom
  Type & set__front_left(
    const int32_t & _arg)
  {
    this->front_left = _arg;
    return *this;
  }
  Type & set__front_right(
    const int32_t & _arg)
  {
    this->front_right = _arg;
    return *this;
  }
  Type & set__back_left(
    const int32_t & _arg)
  {
    this->back_left = _arg;
    return *this;
  }
  Type & set__back_right(
    const int32_t & _arg)
  {
    this->back_right = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    rover_interfaces::msg::WheelEncoders_<ContainerAllocator> *;
  using ConstRawPtr =
    const rover_interfaces::msg::WheelEncoders_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<rover_interfaces::msg::WheelEncoders_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<rover_interfaces::msg::WheelEncoders_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      rover_interfaces::msg::WheelEncoders_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<rover_interfaces::msg::WheelEncoders_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      rover_interfaces::msg::WheelEncoders_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<rover_interfaces::msg::WheelEncoders_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<rover_interfaces::msg::WheelEncoders_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<rover_interfaces::msg::WheelEncoders_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__rover_interfaces__msg__WheelEncoders
    std::shared_ptr<rover_interfaces::msg::WheelEncoders_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__rover_interfaces__msg__WheelEncoders
    std::shared_ptr<rover_interfaces::msg::WheelEncoders_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const WheelEncoders_ & other) const
  {
    if (this->front_left != other.front_left) {
      return false;
    }
    if (this->front_right != other.front_right) {
      return false;
    }
    if (this->back_left != other.back_left) {
      return false;
    }
    if (this->back_right != other.back_right) {
      return false;
    }
    return true;
  }
  bool operator!=(const WheelEncoders_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct WheelEncoders_

// alias to use template instance with default allocator
using WheelEncoders =
  rover_interfaces::msg::WheelEncoders_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace rover_interfaces

#endif  // ROVER_INTERFACES__MSG__DETAIL__WHEEL_ENCODERS__STRUCT_HPP_
