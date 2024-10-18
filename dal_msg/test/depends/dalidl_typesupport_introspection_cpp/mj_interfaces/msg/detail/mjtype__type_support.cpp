// generated from dalidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from mj_interfaces:msg/Mjtype.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dalidl_typesupport_cpp/message_type_support.hpp"
#include "dalidl_typesupport_interface/macros.h"
#include "mj_interfaces/msg/detail/mjtype__struct.hpp"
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

void Mjtype_init_function(
  void * message_memory, dalidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) mj_interfaces::msg::Mjtype(_init);
}

void Mjtype_fini_function(void * message_memory)
{
  auto typed_message = static_cast<mj_interfaces::msg::Mjtype *>(message_memory);
  typed_message->~Mjtype();
}

size_t size_function__Mjtype__unbound_int_arr(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return member->size();
}

const void * get_const_function__Mjtype__unbound_int_arr(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void * get_function__Mjtype__unbound_int_arr(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void fetch_function__Mjtype__unbound_int_arr(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const int32_t *>(
    get_const_function__Mjtype__unbound_int_arr(untyped_member, index));
  auto & value = *reinterpret_cast<int32_t *>(untyped_value);
  value = item;
}

void assign_function__Mjtype__unbound_int_arr(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<int32_t *>(
    get_function__Mjtype__unbound_int_arr(untyped_member, index));
  const auto & value = *reinterpret_cast<const int32_t *>(untyped_value);
  item = value;
}

void resize_function__Mjtype__unbound_int_arr(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  member->resize(size);
}

size_t size_function__Mjtype__five_int_arr(const void * untyped_member)
{
  (void)untyped_member;
  return 5;
}

const void * get_const_function__Mjtype__five_int_arr(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<int32_t, 5> *>(untyped_member);
  return &member[index];
}

void * get_function__Mjtype__five_int_arr(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<int32_t, 5> *>(untyped_member);
  return &member[index];
}

void fetch_function__Mjtype__five_int_arr(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const int32_t *>(
    get_const_function__Mjtype__five_int_arr(untyped_member, index));
  auto & value = *reinterpret_cast<int32_t *>(untyped_value);
  value = item;
}

void assign_function__Mjtype__five_int_arr(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<int32_t *>(
    get_function__Mjtype__five_int_arr(untyped_member, index));
  const auto & value = *reinterpret_cast<const int32_t *>(untyped_value);
  item = value;
}

size_t size_function__Mjtype__up_to_five_int_arr(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return member->size();
}

const void * get_const_function__Mjtype__up_to_five_int_arr(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void * get_function__Mjtype__up_to_five_int_arr(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void fetch_function__Mjtype__up_to_five_int_arr(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const int32_t *>(
    get_const_function__Mjtype__up_to_five_int_arr(untyped_member, index));
  auto & value = *reinterpret_cast<int32_t *>(untyped_value);
  value = item;
}

void assign_function__Mjtype__up_to_five_int_arr(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<int32_t *>(
    get_function__Mjtype__up_to_five_int_arr(untyped_member, index));
  const auto & value = *reinterpret_cast<const int32_t *>(untyped_value);
  item = value;
}

void resize_function__Mjtype__up_to_five_int_arr(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  member->resize(size);
}

size_t size_function__Mjtype__up_to_five_unbounded_strings(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return member->size();
}

const void * get_const_function__Mjtype__up_to_five_unbounded_strings(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void * get_function__Mjtype__up_to_five_unbounded_strings(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void fetch_function__Mjtype__up_to_five_unbounded_strings(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const std::string *>(
    get_const_function__Mjtype__up_to_five_unbounded_strings(untyped_member, index));
  auto & value = *reinterpret_cast<std::string *>(untyped_value);
  value = item;
}

void assign_function__Mjtype__up_to_five_unbounded_strings(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<std::string *>(
    get_function__Mjtype__up_to_five_unbounded_strings(untyped_member, index));
  const auto & value = *reinterpret_cast<const std::string *>(untyped_value);
  item = value;
}

void resize_function__Mjtype__up_to_five_unbounded_strings(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<std::string> *>(untyped_member);
  member->resize(size);
}

size_t size_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return member->size();
}

const void * get_const_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void * get_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void fetch_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const std::string *>(
    get_const_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each(untyped_member, index));
  auto & value = *reinterpret_cast<std::string *>(untyped_value);
  value = item;
}

void assign_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<std::string *>(
    get_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each(untyped_member, index));
  const auto & value = *reinterpret_cast<const std::string *>(untyped_value);
  item = value;
}

void resize_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<std::string> *>(untyped_member);
  member->resize(size);
}

size_t size_function__Mjtype__up_to_five_strings_up_to_ten_characters_each(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return member->size();
}

const void * get_const_function__Mjtype__up_to_five_strings_up_to_ten_characters_each(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void * get_function__Mjtype__up_to_five_strings_up_to_ten_characters_each(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void fetch_function__Mjtype__up_to_five_strings_up_to_ten_characters_each(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const std::string *>(
    get_const_function__Mjtype__up_to_five_strings_up_to_ten_characters_each(untyped_member, index));
  auto & value = *reinterpret_cast<std::string *>(untyped_value);
  value = item;
}

void assign_function__Mjtype__up_to_five_strings_up_to_ten_characters_each(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<std::string *>(
    get_function__Mjtype__up_to_five_strings_up_to_ten_characters_each(untyped_member, index));
  const auto & value = *reinterpret_cast<const std::string *>(untyped_value);
  item = value;
}

void resize_function__Mjtype__up_to_five_strings_up_to_ten_characters_each(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<std::string> *>(untyped_member);
  member->resize(size);
}

static const ::dalidl_typesupport_introspection_cpp::MessageMember Mjtype_message_member_array[22] = {
  {
    "bo",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, bo),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "by",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_OCTET,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, by),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "ch",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, ch),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "f32",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, f32),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "f64",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, f64),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "i8",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_INT8,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, i8),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "i16",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, i16),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "i32",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, i32),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "i64",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_INT64,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, i64),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "u8",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, u8),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "u16",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT16,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, u16),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "u32",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, u32),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "u64",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, u64),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "str",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, str),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "up_to_ten_ch_str",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    10,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, up_to_ten_ch_str),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "unbound_int_arr",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, unbound_int_arr),  // bytes offset in struct
    nullptr,  // default value
    size_function__Mjtype__unbound_int_arr,  // size() function pointer
    get_const_function__Mjtype__unbound_int_arr,  // get_const(index) function pointer
    get_function__Mjtype__unbound_int_arr,  // get(index) function pointer
    fetch_function__Mjtype__unbound_int_arr,  // fetch(index, &value) function pointer
    assign_function__Mjtype__unbound_int_arr,  // assign(index, value) function pointer
    resize_function__Mjtype__unbound_int_arr  // resize(index) function pointer
  },
  {
    "five_int_arr",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    5,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, five_int_arr),  // bytes offset in struct
    nullptr,  // default value
    size_function__Mjtype__five_int_arr,  // size() function pointer
    get_const_function__Mjtype__five_int_arr,  // get_const(index) function pointer
    get_function__Mjtype__five_int_arr,  // get(index) function pointer
    fetch_function__Mjtype__five_int_arr,  // fetch(index, &value) function pointer
    assign_function__Mjtype__five_int_arr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "up_to_five_int_arr",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    5,  // array size
    true,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, up_to_five_int_arr),  // bytes offset in struct
    nullptr,  // default value
    size_function__Mjtype__up_to_five_int_arr,  // size() function pointer
    get_const_function__Mjtype__up_to_five_int_arr,  // get_const(index) function pointer
    get_function__Mjtype__up_to_five_int_arr,  // get(index) function pointer
    fetch_function__Mjtype__up_to_five_int_arr,  // fetch(index, &value) function pointer
    assign_function__Mjtype__up_to_five_int_arr,  // assign(index, value) function pointer
    resize_function__Mjtype__up_to_five_int_arr  // resize(index) function pointer
  },
  {
    "up_to_five_unbounded_strings",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    5,  // array size
    true,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, up_to_five_unbounded_strings),  // bytes offset in struct
    nullptr,  // default value
    size_function__Mjtype__up_to_five_unbounded_strings,  // size() function pointer
    get_const_function__Mjtype__up_to_five_unbounded_strings,  // get_const(index) function pointer
    get_function__Mjtype__up_to_five_unbounded_strings,  // get(index) function pointer
    fetch_function__Mjtype__up_to_five_unbounded_strings,  // fetch(index, &value) function pointer
    assign_function__Mjtype__up_to_five_unbounded_strings,  // assign(index, value) function pointer
    resize_function__Mjtype__up_to_five_unbounded_strings  // resize(index) function pointer
  },
  {
    "unbounded_array_of_strings_up_to_ten_characters_each",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    10,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, unbounded_array_of_strings_up_to_ten_characters_each),  // bytes offset in struct
    nullptr,  // default value
    size_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each,  // size() function pointer
    get_const_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each,  // get_const(index) function pointer
    get_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each,  // get(index) function pointer
    fetch_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each,  // fetch(index, &value) function pointer
    assign_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each,  // assign(index, value) function pointer
    resize_function__Mjtype__unbounded_array_of_strings_up_to_ten_characters_each  // resize(index) function pointer
  },
  {
    "up_to_five_strings_up_to_ten_characters_each",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    10,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    5,  // array size
    true,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, up_to_five_strings_up_to_ten_characters_each),  // bytes offset in struct
    nullptr,  // default value
    size_function__Mjtype__up_to_five_strings_up_to_ten_characters_each,  // size() function pointer
    get_const_function__Mjtype__up_to_five_strings_up_to_ten_characters_each,  // get_const(index) function pointer
    get_function__Mjtype__up_to_five_strings_up_to_ten_characters_each,  // get(index) function pointer
    fetch_function__Mjtype__up_to_five_strings_up_to_ten_characters_each,  // fetch(index, &value) function pointer
    assign_function__Mjtype__up_to_five_strings_up_to_ten_characters_each,  // assign(index, value) function pointer
    resize_function__Mjtype__up_to_five_strings_up_to_ten_characters_each  // resize(index) function pointer
  },
  {
    "under",  // name
    ::dalidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::dalidl_typesupport_introspection_cpp::get_message_type_support_handle<mj_interfaces::msg::Mjtypeunder>(),  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mj_interfaces::msg::Mjtype, under),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::dalidl_typesupport_introspection_cpp::MessageMembers Mjtype_message_members = {
  "mj_interfaces::msg",  // message namespace
  "Mjtype",  // message name
  22,  // number of fields
  sizeof(mj_interfaces::msg::Mjtype),
  false,  // has_any_key_member_
  Mjtype_message_member_array,  // message members
  Mjtype_init_function,  // function to initialize message memory (memory has to be allocated)
  Mjtype_fini_function  // function to terminate message instance (will not free memory)
};

static const dalidl_message_type_support_t Mjtype_message_type_support_handle = {
  ::dalidl_typesupport_introspection_cpp::typesupport_identifier,
  &Mjtype_message_members,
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
get_message_type_support_handle<mj_interfaces::msg::Mjtype>()
{
  return &::mj_interfaces::msg::dalidl_typesupport_introspection_cpp::Mjtype_message_type_support_handle;
}

}  // namespace dalidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const dalidl_message_type_support_t *
DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_introspection_cpp, mj_interfaces, msg, Mjtype)() {
  return &::mj_interfaces::msg::dalidl_typesupport_introspection_cpp::Mjtype_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
