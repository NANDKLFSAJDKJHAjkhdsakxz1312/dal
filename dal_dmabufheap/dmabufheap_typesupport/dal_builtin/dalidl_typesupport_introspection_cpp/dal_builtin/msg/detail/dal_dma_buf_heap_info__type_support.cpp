// generated from dalidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from dal_builtin:msg/DalDmaBufHeapInfo.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dalidl_typesupport_cpp/message_type_support.hpp"
#include "dalidl_typesupport_interface/macros.h"
#include "dal_builtin/msg/detail/dal_dma_buf_heap_info__struct.hpp"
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

void DalDmaBufHeapInfo_init_function(
  void * message_memory, dalidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) dal_builtin::msg::DalDmaBufHeapInfo(_init);
}

void DalDmaBufHeapInfo_fini_function(void * message_memory)
{
  auto typed_message = static_cast<dal_builtin::msg::DalDmaBufHeapInfo *>(message_memory);
  typed_message->~DalDmaBufHeapInfo();
}

static const ::dalidl_typesupport_introspection_cpp::MessageMember DalDmaBufHeapInfo_message_member_array[2] = {
  {
    "event",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_builtin::msg::DalDmaBufHeapInfo, event),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "data",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_builtin::msg::DalDmaBufHeapInfo, data),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::dalidl_typesupport_introspection_cpp::MessageMembers DalDmaBufHeapInfo_message_members = {
  "dal_builtin::msg",  // message namespace
  "DalDmaBufHeapInfo",  // message name
  2,  // number of fields
  sizeof(dal_builtin::msg::DalDmaBufHeapInfo),
  false,  // has_any_key_member_
  DalDmaBufHeapInfo_message_member_array,  // message members
  DalDmaBufHeapInfo_init_function,  // function to initialize message memory (memory has to be allocated)
  DalDmaBufHeapInfo_fini_function  // function to terminate message instance (will not free memory)
};

static const dalidl_message_type_support_t DalDmaBufHeapInfo_message_type_support_handle = {
  ::dalidl_typesupport_introspection_cpp::typesupport_identifier,
  &DalDmaBufHeapInfo_message_members,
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
get_message_type_support_handle<dal_builtin::msg::DalDmaBufHeapInfo>()
{
  return &::dal_builtin::msg::dalidl_typesupport_introspection_cpp::DalDmaBufHeapInfo_message_type_support_handle;
}

}  // namespace dalidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const dalidl_message_type_support_t *
DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_introspection_cpp, dal_builtin, msg, DalDmaBufHeapInfo)() {
  return &::dal_builtin::msg::dalidl_typesupport_introspection_cpp::DalDmaBufHeapInfo_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
