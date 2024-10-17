// generated from dalidl_generator_cpp/resource/idl__struct.hpp.em
// with input from dal_builtin:msg/DalDmaBufHeapInfo.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_builtin/msg/dal_dma_buf_heap_info.hpp"


#ifndef DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_INFO__STRUCT_HPP_
#define DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_INFO__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "dal_msg/dalidl_runtime_cpp/bounded_vector.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__dal_builtin__msg__DalDmaBufHeapInfo __attribute__((deprecated))
#else
# define DEPRECATED__dal_builtin__msg__DalDmaBufHeapInfo __declspec(deprecated)
#endif

namespace dal_builtin
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct DalDmaBufHeapInfo_
{
  using Type = DalDmaBufHeapInfo_<ContainerAllocator>;

  explicit DalDmaBufHeapInfo_(dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->event = 0ul;
      this->data = "";
    }
  }

  explicit DalDmaBufHeapInfo_(const ContainerAllocator & _alloc, dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  : data(_alloc)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->event = 0ul;
      this->data = "";
    }
  }

  // field types and members
  using _event_type =
    uint32_t;
  _event_type event;
  using _data_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _data_type data;

  // setters for named parameter idiom
  Type & set__event(
    const uint32_t & _arg)
  {
    this->event = _arg;
    return *this;
  }
  Type & set__data(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->data = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator> *;
  using ConstRawPtr =
    const dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__dal_builtin__msg__DalDmaBufHeapInfo
    std::shared_ptr<dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__dal_builtin__msg__DalDmaBufHeapInfo
    std::shared_ptr<dal_builtin::msg::DalDmaBufHeapInfo_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DalDmaBufHeapInfo_ & other) const
  {
    if (this->event != other.event) {
      return false;
    }
    if (this->data != other.data) {
      return false;
    }
    return true;
  }
  bool operator!=(const DalDmaBufHeapInfo_ & other) const
  {
    return !this->operator==(other);
  }

  static const char* FullyQualifiedName() {
    return "dal_builtin::msg::DalDmaBufHeapInfo";
  } 

};  // struct DalDmaBufHeapInfo_

// alias to use template instance with default allocator
using DalDmaBufHeapInfo =
  dal_builtin::msg::DalDmaBufHeapInfo_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace dal_builtin

#endif  // DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_INFO__STRUCT_HPP_
