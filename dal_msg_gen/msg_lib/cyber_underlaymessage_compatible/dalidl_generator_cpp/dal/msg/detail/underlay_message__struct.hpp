// generated from dalidl_generator_cpp/resource/idl__struct.hpp.em
// with input from dal:msg/UnderlayMessage.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal/msg/underlay_message.hpp"


#ifndef DAL__MSG__DETAIL__UNDERLAY_MESSAGE__STRUCT_HPP_
#define DAL__MSG__DETAIL__UNDERLAY_MESSAGE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "dal_msg/dalidl_runtime_cpp/bounded_vector.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__dal__msg__UnderlayMessage __attribute__((deprecated))
#else
# define DEPRECATED__dal__msg__UnderlayMessage __declspec(deprecated)
#endif

namespace dal
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct UnderlayMessage_
{
  using Type = UnderlayMessage_<ContainerAllocator>;

  explicit UnderlayMessage_(dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->timestamp = 0l;
      this->seq = 0l;
      this->data = "";
      this->datatype = "";
    }
  }

  explicit UnderlayMessage_(const ContainerAllocator & _alloc, dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  : data(_alloc),
    datatype(_alloc)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->timestamp = 0l;
      this->seq = 0l;
      this->data = "";
      this->datatype = "";
    }
  }

  // field types and members
  using _timestamp_type =
    int32_t;
  _timestamp_type timestamp;
  using _seq_type =
    int32_t;
  _seq_type seq;
  using _data_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _data_type data;
  using _datatype_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _datatype_type datatype;

  // setters for named parameter idiom
  Type & set__timestamp(
    const int32_t & _arg)
  {
    this->timestamp = _arg;
    return *this;
  }
  Type & set__seq(
    const int32_t & _arg)
  {
    this->seq = _arg;
    return *this;
  }
  Type & set__data(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->data = _arg;
    return *this;
  }
  Type & set__datatype(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->datatype = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    dal::msg::UnderlayMessage_<ContainerAllocator> *;
  using ConstRawPtr =
    const dal::msg::UnderlayMessage_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<dal::msg::UnderlayMessage_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<dal::msg::UnderlayMessage_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      dal::msg::UnderlayMessage_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<dal::msg::UnderlayMessage_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      dal::msg::UnderlayMessage_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<dal::msg::UnderlayMessage_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<dal::msg::UnderlayMessage_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<dal::msg::UnderlayMessage_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__dal__msg__UnderlayMessage
    std::shared_ptr<dal::msg::UnderlayMessage_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__dal__msg__UnderlayMessage
    std::shared_ptr<dal::msg::UnderlayMessage_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const UnderlayMessage_ & other) const
  {
    if (this->timestamp != other.timestamp) {
      return false;
    }
    if (this->seq != other.seq) {
      return false;
    }
    if (this->data != other.data) {
      return false;
    }
    if (this->datatype != other.datatype) {
      return false;
    }
    return true;
  }
  bool operator!=(const UnderlayMessage_ & other) const
  {
    return !this->operator==(other);
  }

  static const char* FullyQualifiedName() {
    return "dal::msg::UnderlayMessage";
  } 

};  // struct UnderlayMessage_

// alias to use template instance with default allocator
using UnderlayMessage =
  dal::msg::UnderlayMessage_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace dal

#endif  // DAL__MSG__DETAIL__UNDERLAY_MESSAGE__STRUCT_HPP_
