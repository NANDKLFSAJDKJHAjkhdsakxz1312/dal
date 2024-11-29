// generated from dalidl_typesupport_fastrtps_cpp/resource/idl__dalidl_typesupport_fastrtps_cpp.hpp.em
// with input from dal_test_framework:msg/BaseType.idl
// generated code does not contain a copyright notice

#ifndef DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include <cstddef>
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dalidl_typesupport_interface/macros.h"
#include "dal_test_framework/msg/detail/base_type__struct.hpp"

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

#define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_test_framework

namespace dal_test_framework
{

#define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_test_framework

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_test_framework
cdr_serialize(
  const dal_test_framework::msg::BaseType & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_test_framework
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  dal_test_framework::msg::BaseType & ros_message);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_test_framework
get_serialized_size(
  const dal_test_framework::msg::BaseType & ros_message,
  size_t current_alignment);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_test_framework
max_serialized_size_BaseType(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_test_framework
cdr_serialize_key(
  const dal_test_framework::msg::BaseType & ros_message,
  eprosima::fastcdr::Cdr &);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_test_framework
get_serialized_size_key(
  const dal_test_framework::msg::BaseType & ros_message,
  size_t current_alignment);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_test_framework
max_serialized_size_key_BaseType(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace dal_test_framework

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_test_framework
const dalidl_message_type_support_t *
  DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_fastrtps_cpp, dal_test_framework, msg, BaseType)();

#ifdef __cplusplus
}
#endif

#endif  // DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
