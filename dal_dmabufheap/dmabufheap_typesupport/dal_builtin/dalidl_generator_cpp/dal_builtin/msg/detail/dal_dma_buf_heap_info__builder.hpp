// generated from dalidl_generator_cpp/resource/idl__builder.hpp.em
// with input from dal_builtin:msg/DalDmaBufHeapInfo.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_builtin/msg/dal_dma_buf_heap_info.hpp"


#ifndef DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_INFO__BUILDER_HPP_
#define DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_INFO__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "dal_builtin/msg/detail/dal_dma_buf_heap_info__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


namespace dal_builtin
{

namespace msg
{

namespace builder
{

class Init_DalDmaBufHeapInfo_data
{
public:
  explicit Init_DalDmaBufHeapInfo_data(::dal_builtin::msg::DalDmaBufHeapInfo & msg)
  : msg_(msg)
  {}
  ::dal_builtin::msg::DalDmaBufHeapInfo data(::dal_builtin::msg::DalDmaBufHeapInfo::_data_type arg)
  {
    msg_.data = std::move(arg);
    return std::move(msg_);
  }

private:
  ::dal_builtin::msg::DalDmaBufHeapInfo msg_;
};

class Init_DalDmaBufHeapInfo_event
{
public:
  Init_DalDmaBufHeapInfo_event()
  : msg_(::dalidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DalDmaBufHeapInfo_data event(::dal_builtin::msg::DalDmaBufHeapInfo::_event_type arg)
  {
    msg_.event = std::move(arg);
    return Init_DalDmaBufHeapInfo_data(msg_);
  }

private:
  ::dal_builtin::msg::DalDmaBufHeapInfo msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::dal_builtin::msg::DalDmaBufHeapInfo>()
{
  return dal_builtin::msg::builder::Init_DalDmaBufHeapInfo_event();
}

}  // namespace dal_builtin

#endif  // DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_INFO__BUILDER_HPP_
