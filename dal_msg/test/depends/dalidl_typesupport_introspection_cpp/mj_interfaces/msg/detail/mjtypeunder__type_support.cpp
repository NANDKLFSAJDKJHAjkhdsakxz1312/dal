// generated from dalidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from mj_interfaces:msg/Mjtypeunder.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dalidl_typesupport_cpp/message_type_support.hpp"
#include "dalidl_typesupport_interface/macros.h"
#include "mj_interfaces/msg/detail/mjtypeunder__struct.hpp"
#include "dalidl_typesupport_introspection_cpp/field_types.hpp"
#include "dalidl_typesupport_introspection_cpp/identifier.hpp"
#include "dalidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "dalidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "dalidl_typesupport_introspection_cpp/visibility_control.h"

namespace mj_interfaces
{

namespace msg
{

namespace dalidl_typesupport_introspection_cpp
{

void Mjtypeunder_init_function(
  void * message_memory, dalidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) mj_interfaces::msg::Mjtypeunder(_init);
}

void Mjtypeunder_fini_function(void * message_memory)
{
  auto typed_message = static_cast<mj_interfaces::msg::Mjtypeunder *>(message_memory);
  typed_message->~Mjtypeunder();
}

size_t size_function__Mjtypeunder__un_int_arr(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return member->size();
}

const void * get_const_function__Mjtypeunder__un_int_arr(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void * get_function__Mjtypeunder__un_int_arr(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void fetch_function__Mjtypeunder__un_int_arr(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const int32_t *>(
    get_const_function__Mjtypeunder__un_int_arr(untyped_member, index));
  auto & value = *reinterpret_cast<int32_t *>(untyped_value);
  value = item;
}

void assign_function__Mjtypeunder__un_int_arr(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<int32_t *>(
    get_function__Mjtypeunder__un_int_arr(untyped_member, index));
  const auto & value = *reinterpret_cast<const int32_t *>(untyped_value);
  item = value;
}

void resize_function__Mjtypeunder__un_int_arr(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  member->resize(size);
}

static const ::dalidl_typesupport_introspection_cpp::MessageMember Mjtypeunder_message_member_array[2] = {
  {
    "name",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtypeunder, name),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "un_int_arr",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtypeunder, un_int_arr),  // bytes offset in struct
    nullptr,  // default value
    size_function__Mjtypeunder__un_int_arr,  // size() function pointer
    get_const_function__Mjtypeunder__un_int_arr,  // get_const(index) function pointer
    get_function__Mjtypeunder__un_int_arr,  // get(index) function pointer
    fetch_function__Mjtypeunder__un_int_arr,  // fetch(index, &value) function pointer
    assign_function__Mjtypeunder__un_int_arr,  // assign(index, value) function pointer
    resize_function__Mjtypeunder__un_int_arr  // resize(index) function pointer
  }
};

static const ::dalidl_typesupport_introspection_cpp::MessageMembers Mjtypeunder_message_members = {
  "mj_interfaces::msg",  // message namespace
  "Mjtypeunder",  // message name
  2,  // number of fields
  sizeof(mj_interfaces::msg::Mjtypeunder),
  false,  // has_any_key_member_
  Mjtypeunder_message_member_array,  // message members
  Mjtypeunder_init_function,  // function to initialize message memory (memory has to be allocated)
  Mjtypeunder_fini_function  // function to terminate message instance (will not free memory)
};

static const dalidl_message_type_support_t Mjtypeunder_message_type_support_handle = {
  ::dalidl_typesupport_introspection_cpp::typesupport_identifier,
  &Mjtypeunder_message_members,
  get_message_typesupport_handle_function,
  nullptr,
  nullptr,
  nullptr,
};

}  // namespace dalidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace mj_interfaces


namespace dalidl_typesupport_introspection_cpp
{

template<>
DALIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const dalidl_message_type_support_t *
get_message_type_support_handle<mj_interfaces::msg::Mjtypeunder>()
{
  return &::mj_interfaces::msg::dalidl_typesupport_introspection_cpp::Mjtypeunder_message_type_support_handle;
}

}  // namespace dalidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const dalidl_message_type_support_t *
DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_introspection_cpp, mj_interfaces, msg, Mjtypeunder)() {
  return &::mj_interfaces::msg::dalidl_typesupport_introspection_cpp::Mjtypeunder_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
