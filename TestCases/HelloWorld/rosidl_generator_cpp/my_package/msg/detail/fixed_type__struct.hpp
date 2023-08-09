// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from my_package:msg/FixedType.idl
// generated code does not contain a copyright notice

#ifndef MY_PACKAGE__MSG__DETAIL__FIXED_TYPE__STRUCT_HPP_
#define MY_PACKAGE__MSG__DETAIL__FIXED_TYPE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__my_package__msg__FixedType __attribute__((deprecated))
#else
# define DEPRECATED__my_package__msg__FixedType __declspec(deprecated)
#endif

namespace my_package
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct FixedType_
{
  using Type = FixedType_<ContainerAllocator>;

  explicit FixedType_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->bo = false;
      this->by = 0;
    }
  }

  explicit FixedType_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->bo = false;
      this->by = 0;
    }
  }

  // field types and members
  using _bo_type =
    bool;
  _bo_type bo;
  using _by_type =
    unsigned char;
  _by_type by;

  // setters for named parameter idiom
  Type & set__bo(
    const bool & _arg)
  {
    this->bo = _arg;
    return *this;
  }
  Type & set__by(
    const unsigned char & _arg)
  {
    this->by = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    my_package::msg::FixedType_<ContainerAllocator> *;
  using ConstRawPtr =
    const my_package::msg::FixedType_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<my_package::msg::FixedType_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<my_package::msg::FixedType_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      my_package::msg::FixedType_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<my_package::msg::FixedType_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      my_package::msg::FixedType_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<my_package::msg::FixedType_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<my_package::msg::FixedType_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<my_package::msg::FixedType_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__my_package__msg__FixedType
    std::shared_ptr<my_package::msg::FixedType_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__my_package__msg__FixedType
    std::shared_ptr<my_package::msg::FixedType_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const FixedType_ & other) const
  {
    if (this->bo != other.bo) {
      return false;
    }
    if (this->by != other.by) {
      return false;
    }
    return true;
  }
  bool operator!=(const FixedType_ & other) const
  {
    return !this->operator==(other);
  }

  static const char* FullyQualifiedName() {
    return "my_package::msg::FixedType";
  } 

};  // struct FixedType_

// alias to use template instance with default allocator
using FixedType =
  my_package::msg::FixedType_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace my_package

#endif  // MY_PACKAGE__MSG__DETAIL__FIXED_TYPE__STRUCT_HPP_
