// generated from dalidl_generator_cpp/resource/idl__struct.hpp.em
// with input from mj_interfaces:msg/Mjtypeunder.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "mj_interfaces/msg/mjtypeunder.hpp"


#ifndef MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__STRUCT_HPP_
#define MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "dal_msg/dalidl_runtime_cpp/bounded_vector.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__mj_interfaces__msg__Mjtypeunder __attribute__((deprecated))
#else
# define DEPRECATED__mj_interfaces__msg__Mjtypeunder __declspec(deprecated)
#endif

namespace mj_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct Mjtypeunder_
{
  using Type = Mjtypeunder_<ContainerAllocator>;

  explicit Mjtypeunder_(dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->name = "";
    }
  }

  explicit Mjtypeunder_(const ContainerAllocator & _alloc, dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  : name(_alloc)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->name = "";
    }
  }

  // field types and members
  using _name_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _name_type name;
  using _un_int_arr_type =
    std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>>;
  _un_int_arr_type un_int_arr;

  // setters for named parameter idiom
  Type & set__name(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->name = _arg;
    return *this;
  }
  Type & set__un_int_arr(
    const std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>> & _arg)
  {
    this->un_int_arr = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    mj_interfaces::msg::Mjtypeunder_<ContainerAllocator> *;
  using ConstRawPtr =
    const mj_interfaces::msg::Mjtypeunder_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<mj_interfaces::msg::Mjtypeunder_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<mj_interfaces::msg::Mjtypeunder_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      mj_interfaces::msg::Mjtypeunder_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<mj_interfaces::msg::Mjtypeunder_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      mj_interfaces::msg::Mjtypeunder_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<mj_interfaces::msg::Mjtypeunder_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<mj_interfaces::msg::Mjtypeunder_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<mj_interfaces::msg::Mjtypeunder_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__mj_interfaces__msg__Mjtypeunder
    std::shared_ptr<mj_interfaces::msg::Mjtypeunder_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__mj_interfaces__msg__Mjtypeunder
    std::shared_ptr<mj_interfaces::msg::Mjtypeunder_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Mjtypeunder_ & other) const
  {
    if (this->name != other.name) {
      return false;
    }
    if (this->un_int_arr != other.un_int_arr) {
      return false;
    }
    return true;
  }
  bool operator!=(const Mjtypeunder_ & other) const
  {
    return !this->operator==(other);
  }

  static const char* FullyQualifiedName() {
    return "mj_interfaces::msg::Mjtypeunder";
  } 

};  // struct Mjtypeunder_

// alias to use template instance with default allocator
using Mjtypeunder =
  mj_interfaces::msg::Mjtypeunder_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace mj_interfaces

#endif  // MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__STRUCT_HPP_
