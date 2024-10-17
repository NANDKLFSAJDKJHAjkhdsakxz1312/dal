// generated from dalidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from dal_builtin:msg/DalDmaBufHeapSendNotifyMsg.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dalidl_typesupport_cpp/message_type_support.hpp"
#include "dalidl_typesupport_interface/macros.h"
#include "dal_builtin/msg/detail/dal_dma_buf_heap_send_notify_msg__struct.hpp"
#include "dalidl_typesupport_introspection_cpp/field_types.hpp"
#include "dalidl_typesupport_introspection_cpp/identifier.hpp"
#include "dalidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "dalidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "dalidl_typesupport_introspection_cpp/visibility_control.h"

namespace dal_builtin
{

namespace msg
{

namespace dalidl_typesupport_introspection_cpp
{

void DalDmaBufHeapSendNotifyMsg_init_function(
  void * message_memory, dalidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) dal_builtin::msg::DalDmaBufHeapSendNotifyMsg(_init);
}

void DalDmaBufHeapSendNotifyMsg_fini_function(void * message_memory)
{
  auto typed_message = static_cast<dal_builtin::msg::DalDmaBufHeapSendNotifyMsg *>(message_memory);
  typed_message->~DalDmaBufHeapSendNotifyMsg();
}

size_t size_function__DalDmaBufHeapSendNotifyMsg__uuid(const void * untyped_member)
{
  (void)untyped_member;
  return 16;
}

const void * get_const_function__DalDmaBufHeapSendNotifyMsg__uuid(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<uint8_t, 16> *>(untyped_member);
  return &member[index];
}

void * get_function__DalDmaBufHeapSendNotifyMsg__uuid(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<uint8_t, 16> *>(untyped_member);
  return &member[index];
}

void fetch_function__DalDmaBufHeapSendNotifyMsg__uuid(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const uint8_t *>(
    get_const_function__DalDmaBufHeapSendNotifyMsg__uuid(untyped_member, index));
  auto & value = *reinterpret_cast<uint8_t *>(untyped_value);
  value = item;
}

void assign_function__DalDmaBufHeapSendNotifyMsg__uuid(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<uint8_t *>(
    get_function__DalDmaBufHeapSendNotifyMsg__uuid(untyped_member, index));
  const auto & value = *reinterpret_cast<const uint8_t *>(untyped_value);
  item = value;
}

static const ::dalidl_typesupport_introspection_cpp::MessageMember DalDmaBufHeapSendNotifyMsg_message_member_array[6] = {
  {
    "global_fd",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_builtin::msg::DalDmaBufHeapSendNotifyMsg, global_fd),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "offset",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_builtin::msg::DalDmaBufHeapSendNotifyMsg, offset),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "mmap_size",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_builtin::msg::DalDmaBufHeapSendNotifyMsg, mmap_size),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "msg_size",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_builtin::msg::DalDmaBufHeapSendNotifyMsg, msg_size),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "index",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_builtin::msg::DalDmaBufHeapSendNotifyMsg, index),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "uuid",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    16,  // array size
    false,  // is upper bound
    offsetof(dal_builtin::msg::DalDmaBufHeapSendNotifyMsg, uuid),  // bytes offset in struct
    nullptr,  // default value
    size_function__DalDmaBufHeapSendNotifyMsg__uuid,  // size() function pointer
    get_const_function__DalDmaBufHeapSendNotifyMsg__uuid,  // get_const(index) function pointer
    get_function__DalDmaBufHeapSendNotifyMsg__uuid,  // get(index) function pointer
    fetch_function__DalDmaBufHeapSendNotifyMsg__uuid,  // fetch(index, &value) function pointer
    assign_function__DalDmaBufHeapSendNotifyMsg__uuid,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::dalidl_typesupport_introspection_cpp::MessageMembers DalDmaBufHeapSendNotifyMsg_message_members = {
  "dal_builtin::msg",  // message namespace
  "DalDmaBufHeapSendNotifyMsg",  // message name
  6,  // number of fields
  sizeof(dal_builtin::msg::DalDmaBufHeapSendNotifyMsg),
  false,  // has_any_key_member_
  DalDmaBufHeapSendNotifyMsg_message_member_array,  // message members
  DalDmaBufHeapSendNotifyMsg_init_function,  // function to initialize message memory (memory has to be allocated)
  DalDmaBufHeapSendNotifyMsg_fini_function  // function to terminate message instance (will not free memory)
};

static const dalidl_message_type_support_t DalDmaBufHeapSendNotifyMsg_message_type_support_handle = {
  ::dalidl_typesupport_introspection_cpp::typesupport_identifier,
  &DalDmaBufHeapSendNotifyMsg_message_members,
  get_message_typesupport_handle_function,
  nullptr,
  nullptr,
  nullptr,
};

}  // namespace dalidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace dal_builtin


namespace dalidl_typesupport_introspection_cpp
{

template<>
DALIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const dalidl_message_type_support_t *
get_message_type_support_handle<dal_builtin::msg::DalDmaBufHeapSendNotifyMsg>()
{
  return &::dal_builtin::msg::dalidl_typesupport_introspection_cpp::DalDmaBufHeapSendNotifyMsg_message_type_support_handle;
}

}  // namespace dalidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const dalidl_message_type_support_t *
DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_introspection_cpp, dal_builtin, msg, DalDmaBufHeapSendNotifyMsg)() {
  return &::dal_builtin::msg::dalidl_typesupport_introspection_cpp::DalDmaBufHeapSendNotifyMsg_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
