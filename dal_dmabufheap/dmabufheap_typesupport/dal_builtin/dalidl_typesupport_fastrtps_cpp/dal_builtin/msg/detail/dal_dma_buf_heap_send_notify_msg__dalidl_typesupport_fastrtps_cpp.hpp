// generated from dalidl_typesupport_fastrtps_cpp/resource/idl__dalidl_typesupport_fastrtps_cpp.hpp.em
// with input from dal_builtin:msg/DalDmaBufHeapSendNotifyMsg.idl
// generated code does not contain a copyright notice

#ifndef DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_SEND_NOTIFY_MSG__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_SEND_NOTIFY_MSG__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include <cstddef>
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dalidl_typesupport_interface/macros.h"
#include "dal_builtin/msg/detail/dal_dma_buf_heap_send_notify_msg__struct.hpp"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

#include "fastcdr/Cdr.h"

#define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_builtin

namespace dal_builtin
{

#define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_builtin

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_builtin
cdr_serialize(
  const dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_builtin
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & ros_message);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_builtin
get_serialized_size(
  const dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & ros_message,
  size_t current_alignment);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_builtin
max_serialized_size_DalDmaBufHeapSendNotifyMsg(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_builtin
cdr_serialize_key(
  const dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & ros_message,
  eprosima::fastcdr::Cdr &);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_builtin
get_serialized_size_key(
  const dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & ros_message,
  size_t current_alignment);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_builtin
max_serialized_size_key_DalDmaBufHeapSendNotifyMsg(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace dal_builtin

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_builtin
const dalidl_message_type_support_t *
  DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_fastrtps_cpp, dal_builtin, msg, DalDmaBufHeapSendNotifyMsg)();

#ifdef __cplusplus
}
#endif

#endif  // DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_SEND_NOTIFY_MSG__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
