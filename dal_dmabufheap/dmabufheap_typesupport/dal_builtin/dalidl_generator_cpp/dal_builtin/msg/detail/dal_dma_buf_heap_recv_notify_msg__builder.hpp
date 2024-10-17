// generated from dalidl_generator_cpp/resource/idl__builder.hpp.em
// with input from dal_builtin:msg/DalDmaBufHeapRecvNotifyMsg.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_builtin/msg/dal_dma_buf_heap_recv_notify_msg.hpp"


#ifndef DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_RECV_NOTIFY_MSG__BUILDER_HPP_
#define DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_RECV_NOTIFY_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "dal_builtin/msg/detail/dal_dma_buf_heap_recv_notify_msg__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


namespace dal_builtin
{

namespace msg
{

namespace builder
{

class Init_DalDmaBufHeapRecvNotifyMsg_uuid
{
public:
  explicit Init_DalDmaBufHeapRecvNotifyMsg_uuid(::dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg & msg)
  : msg_(msg)
  {}
  ::dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg uuid(::dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg::_uuid_type arg)
  {
    msg_.uuid = std::move(arg);
    return std::move(msg_);
  }

private:
  ::dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg msg_;
};

class Init_DalDmaBufHeapRecvNotifyMsg_index
{
public:
  Init_DalDmaBufHeapRecvNotifyMsg_index()
  : msg_(::dalidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DalDmaBufHeapRecvNotifyMsg_uuid index(::dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg::_index_type arg)
  {
    msg_.index = std::move(arg);
    return Init_DalDmaBufHeapRecvNotifyMsg_uuid(msg_);
  }

private:
  ::dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg>()
{
  return dal_builtin::msg::builder::Init_DalDmaBufHeapRecvNotifyMsg_index();
}

}  // namespace dal_builtin

#endif  // DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_RECV_NOTIFY_MSG__BUILDER_HPP_
