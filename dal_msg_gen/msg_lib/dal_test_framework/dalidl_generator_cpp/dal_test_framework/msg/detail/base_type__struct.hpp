// generated from dalidl_generator_cpp/resource/idl__struct.hpp.em
// with input from dal_test_framework:msg/BaseType.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_test_framework/msg/base_type.hpp"


#ifndef DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__STRUCT_HPP_
#define DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "dal_msg/dalidl_runtime_cpp/bounded_vector.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__dal_test_framework__msg__BaseType __attribute__((deprecated))
#else
# define DEPRECATED__dal_test_framework__msg__BaseType __declspec(deprecated)
#endif

namespace dal_test_framework
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct BaseType_
{
  using Type = BaseType_<ContainerAllocator>;

  explicit BaseType_(dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->seq = 0ull;
      this->total = 0ull;
      std::fill<typename std::array<uint8_t, 16>::iterator, uint8_t>(this->writer_guid.begin(), this->writer_guid.end(), 0);
      this->writer_name = "";
      this->timestamp = 0ull;
      this->content = "";
    }
  }

  explicit BaseType_(const ContainerAllocator & _alloc, dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  : writer_guid(_alloc),
    writer_name(_alloc),
    content(_alloc)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->seq = 0ull;
      this->total = 0ull;
      std::fill<typename std::array<uint8_t, 16>::iterator, uint8_t>(this->writer_guid.begin(), this->writer_guid.end(), 0);
      this->writer_name = "";
      this->timestamp = 0ull;
      this->content = "";
    }
  }

  // field types and members
  using _seq_type =
    uint64_t;
  _seq_type seq;
  using _total_type =
    uint64_t;
  _total_type total;
  using _writer_guid_type =
    std::array<uint8_t, 16>;
  _writer_guid_type writer_guid;
  using _writer_name_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _writer_name_type writer_name;
  using _timestamp_type =
    uint64_t;
  _timestamp_type timestamp;
  using _content_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _content_type content;

  // setters for named parameter idiom
  Type & set__seq(
    const uint64_t & _arg)
  {
    this->seq = _arg;
    return *this;
  }
  Type & set__total(
    const uint64_t & _arg)
  {
    this->total = _arg;
    return *this;
  }
  Type & set__writer_guid(
    const std::array<uint8_t, 16> & _arg)
  {
    this->writer_guid = _arg;
    return *this;
  }
  Type & set__writer_name(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->writer_name = _arg;
    return *this;
  }
  Type & set__timestamp(
    const uint64_t & _arg)
  {
    this->timestamp = _arg;
    return *this;
  }
  Type & set__content(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->content = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    dal_test_framework::msg::BaseType_<ContainerAllocator> *;
  using ConstRawPtr =
    const dal_test_framework::msg::BaseType_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<dal_test_framework::msg::BaseType_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<dal_test_framework::msg::BaseType_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      dal_test_framework::msg::BaseType_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<dal_test_framework::msg::BaseType_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      dal_test_framework::msg::BaseType_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<dal_test_framework::msg::BaseType_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<dal_test_framework::msg::BaseType_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<dal_test_framework::msg::BaseType_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__dal_test_framework__msg__BaseType
    std::shared_ptr<dal_test_framework::msg::BaseType_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__dal_test_framework__msg__BaseType
    std::shared_ptr<dal_test_framework::msg::BaseType_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const BaseType_ & other) const
  {
    if (this->seq != other.seq) {
      return false;
    }
    if (this->total != other.total) {
      return false;
    }
    if (this->writer_guid != other.writer_guid) {
      return false;
    }
    if (this->writer_name != other.writer_name) {
      return false;
    }
    if (this->timestamp != other.timestamp) {
      return false;
    }
    if (this->content != other.content) {
      return false;
    }
    return true;
  }
  bool operator!=(const BaseType_ & other) const
  {
    return !this->operator==(other);
  }

  static const char* FullyQualifiedName() {
    return "dal_test_framework::msg::BaseType";
  } 

};  // struct BaseType_

// alias to use template instance with default allocator
using BaseType =
  dal_test_framework::msg::BaseType_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace dal_test_framework

#endif  // DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__STRUCT_HPP_
