// generated from dalidl_generator_cpp/resource/idl__builder.hpp.em
// with input from dal_builtin:msg/DalDmaBufHeapSendNotifyMsg.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_builtin/msg/dal_dma_buf_heap_send_notify_msg.hpp"


#ifndef DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_SEND_NOTIFY_MSG__BUILDER_HPP_
#define DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_SEND_NOTIFY_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "dal_builtin/msg/detail/dal_dma_buf_heap_send_notify_msg__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


namespace dal_builtin
{

namespace msg
{

namespace builder
{

class Init_DalDmaBufHeapSendNotifyMsg_uuid
{
public:
  explicit Init_DalDmaBufHeapSendNotifyMsg_uuid(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & msg)
  : msg_(msg)
  {}
  ::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg uuid(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg::_uuid_type arg)
  {
    msg_.uuid = std::move(arg);
    return std::move(msg_);
  }

private:
  ::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg msg_;
};

class Init_DalDmaBufHeapSendNotifyMsg_index
{
public:
  explicit Init_DalDmaBufHeapSendNotifyMsg_index(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & msg)
  : msg_(msg)
  {}
  Init_DalDmaBufHeapSendNotifyMsg_uuid index(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg::_index_type arg)
  {
    msg_.index = std::move(arg);
    return Init_DalDmaBufHeapSendNotifyMsg_uuid(msg_);
  }

private:
  ::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg msg_;
};

class Init_DalDmaBufHeapSendNotifyMsg_msg_size
{
public:
  explicit Init_DalDmaBufHeapSendNotifyMsg_msg_size(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & msg)
  : msg_(msg)
  {}
  Init_DalDmaBufHeapSendNotifyMsg_index msg_size(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg::_msg_size_type arg)
  {
    msg_.msg_size = std::move(arg);
    return Init_DalDmaBufHeapSendNotifyMsg_index(msg_);
  }

private:
  ::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg msg_;
};

class Init_DalDmaBufHeapSendNotifyMsg_mmap_size
{
public:
  explicit Init_DalDmaBufHeapSendNotifyMsg_mmap_size(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & msg)
  : msg_(msg)
  {}
  Init_DalDmaBufHeapSendNotifyMsg_msg_size mmap_size(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg::_mmap_size_type arg)
  {
    msg_.mmap_size = std::move(arg);
    return Init_DalDmaBufHeapSendNotifyMsg_msg_size(msg_);
  }

private:
  ::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg msg_;
};

class Init_DalDmaBufHeapSendNotifyMsg_offset
{
public:
  explicit Init_DalDmaBufHeapSendNotifyMsg_offset(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & msg)
  : msg_(msg)
  {}
  Init_DalDmaBufHeapSendNotifyMsg_mmap_size offset(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg::_offset_type arg)
  {
    msg_.offset = std::move(arg);
    return Init_DalDmaBufHeapSendNotifyMsg_mmap_size(msg_);
  }

private:
  ::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg msg_;
};

class Init_DalDmaBufHeapSendNotifyMsg_global_fd
{
public:
  Init_DalDmaBufHeapSendNotifyMsg_global_fd()
  : msg_(::dalidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DalDmaBufHeapSendNotifyMsg_offset global_fd(::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg::_global_fd_type arg)
  {
    msg_.global_fd = std::move(arg);
    return Init_DalDmaBufHeapSendNotifyMsg_offset(msg_);
  }

private:
  ::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::dal_builtin::msg::DalDmaBufHeapSendNotifyMsg>()
{
  return dal_builtin::msg::builder::Init_DalDmaBufHeapSendNotifyMsg_global_fd();
}

}  // namespace dal_builtin

#endif  // DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_SEND_NOTIFY_MSG__BUILDER_HPP_
