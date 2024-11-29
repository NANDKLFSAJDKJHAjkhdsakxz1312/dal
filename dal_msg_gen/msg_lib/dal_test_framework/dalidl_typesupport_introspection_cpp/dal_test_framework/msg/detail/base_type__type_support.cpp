// generated from dalidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from dal_test_framework:msg/BaseType.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dalidl_typesupport_cpp/message_type_support.hpp"
#include "dalidl_typesupport_interface/macros.h"
#include "dal_test_framework/msg/detail/base_type__struct.hpp"
#include "dalidl_typesupport_introspection_cpp/field_types.hpp"
#include "dalidl_typesupport_introspection_cpp/identifier.hpp"
#include "dalidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "dalidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "dalidl_typesupport_introspection_cpp/visibility_control.h"

namespace dal_test_framework
{

namespace msg
{

namespace dalidl_typesupport_introspection_cpp
{

void BaseType_init_function(
  void * message_memory, dalidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) dal_test_framework::msg::BaseType(_init);
}

void BaseType_fini_function(void * message_memory)
{
  auto typed_message = static_cast<dal_test_framework::msg::BaseType *>(message_memory);
  typed_message->~BaseType();
}

size_t size_function__BaseType__writer_guid(const void * untyped_member)
{
  (void)untyped_member;
  return 16;
}

const void * get_const_function__BaseType__writer_guid(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<uint8_t, 16> *>(untyped_member);
  return &member[index];
}

void * get_function__BaseType__writer_guid(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<uint8_t, 16> *>(untyped_member);
  return &member[index];
}

void fetch_function__BaseType__writer_guid(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const uint8_t *>(
    get_const_function__BaseType__writer_guid(untyped_member, index));
  auto & value = *reinterpret_cast<uint8_t *>(untyped_value);
  value = item;
}

void assign_function__BaseType__writer_guid(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<uint8_t *>(
    get_function__BaseType__writer_guid(untyped_member, index));
  const auto & value = *reinterpret_cast<const uint8_t *>(untyped_value);
  item = value;
}

static const ::dalidl_typesupport_introspection_cpp::MessageMember BaseType_message_member_array[6] = {
  {
    "seq",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_test_framework::msg::BaseType, seq),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "total",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_test_framework::msg::BaseType, total),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "writer_guid",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    16,  // array size
    false,  // is upper bound
    offsetof(dal_test_framework::msg::BaseType, writer_guid),  // bytes offset in struct
    nullptr,  // default value
    size_function__BaseType__writer_guid,  // size() function pointer
    get_const_function__BaseType__writer_guid,  // get_const(index) function pointer
    get_function__BaseType__writer_guid,  // get(index) function pointer
    fetch_function__BaseType__writer_guid,  // fetch(index, &value) function pointer
    assign_function__BaseType__writer_guid,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "writer_name",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_test_framework::msg::BaseType, writer_name),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "timestamp",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_test_framework::msg::BaseType, timestamp),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "content",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(dal_test_framework::msg::BaseType, content),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::dalidl_typesupport_introspection_cpp::MessageMembers BaseType_message_members = {
  "dal_test_framework::msg",  // message namespace
  "BaseType",  // message name
  6,  // number of fields
  sizeof(dal_test_framework::msg::BaseType),
  false,  // has_any_key_member_
  BaseType_message_member_array,  // message members
  BaseType_init_function,  // function to initialize message memory (memory has to be allocated)
  BaseType_fini_function  // function to terminate message instance (will not free memory)
};

static const dalidl_message_type_support_t BaseType_message_type_support_handle = {
  ::dalidl_typesupport_introspection_cpp::typesupport_identifier,
  &BaseType_message_members,
  get_message_typesupport_handle_function,
  nullptr,
  nullptr,
  nullptr,
};

}  // namespace dalidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace dal_test_framework


namespace dalidl_typesupport_introspection_cpp
{

template<>
DALIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const dalidl_message_type_support_t *
get_message_type_support_handle<dal_test_framework::msg::BaseType>()
{
  return &::dal_test_framework::msg::dalidl_typesupport_introspection_cpp::BaseType_message_type_support_handle;
}

}  // namespace dalidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const dalidl_message_type_support_t *
DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_introspection_cpp, dal_test_framework, msg, BaseType)() {
  return &::dal_test_framework::msg::dalidl_typesupport_introspection_cpp::BaseType_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
