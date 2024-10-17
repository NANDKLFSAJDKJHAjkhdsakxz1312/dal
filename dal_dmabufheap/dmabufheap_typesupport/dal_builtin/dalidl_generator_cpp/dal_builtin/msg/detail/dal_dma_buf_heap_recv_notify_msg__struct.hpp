// generated from dalidl_generator_cpp/resource/idl__struct.hpp.em
// with input from dal_builtin:msg/DalDmaBufHeapRecvNotifyMsg.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_builtin/msg/dal_dma_buf_heap_recv_notify_msg.hpp"


#ifndef DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_RECV_NOTIFY_MSG__STRUCT_HPP_
#define DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_RECV_NOTIFY_MSG__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "dal_msg/dalidl_runtime_cpp/bounded_vector.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg __attribute__((deprecated))
#else
# define DEPRECATED__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg __declspec(deprecated)
#endif

namespace dal_builtin
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct DalDmaBufHeapRecvNotifyMsg_
{
  using Type = DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator>;

  explicit DalDmaBufHeapRecvNotifyMsg_(dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->index = 0ul;
      std::fill<typename std::array<uint8_t, 16>::iterator, uint8_t>(this->uuid.begin(), this->uuid.end(), 0);
    }
  }

  explicit DalDmaBufHeapRecvNotifyMsg_(const ContainerAllocator & _alloc, dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  : uuid(_alloc)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->index = 0ul;
      std::fill<typename std::array<uint8_t, 16>::iterator, uint8_t>(this->uuid.begin(), this->uuid.end(), 0);
    }
  }

  // field types and members
  using _index_type =
    uint32_t;
  _index_type index;
  using _uuid_type =
    std::array<uint8_t, 16>;
  _uuid_type uuid;

  // setters for named parameter idiom
  Type & set__index(
    const uint32_t & _arg)
  {
    this->index = _arg;
    return *this;
  }
  Type & set__uuid(
    const std::array<uint8_t, 16> & _arg)
  {
    this->uuid = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator> *;
  using ConstRawPtr =
    const dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg
    std::shared_ptr<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg
    std::shared_ptr<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DalDmaBufHeapRecvNotifyMsg_ & other) const
  {
    if (this->index != other.index) {
      return false;
    }
    if (this->uuid != other.uuid) {
      return false;
    }
    return true;
  }
  bool operator!=(const DalDmaBufHeapRecvNotifyMsg_ & other) const
  {
    return !this->operator==(other);
  }

  static const char* FullyQualifiedName() {
    return "dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg";
  } 

};  // struct DalDmaBufHeapRecvNotifyMsg_

// alias to use template instance with default allocator
using DalDmaBufHeapRecvNotifyMsg =
  dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace dal_builtin

#endif  // DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_RECV_NOTIFY_MSG__STRUCT_HPP_
