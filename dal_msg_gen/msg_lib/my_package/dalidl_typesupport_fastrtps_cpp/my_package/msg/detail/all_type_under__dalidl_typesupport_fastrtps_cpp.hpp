// generated from dalidl_typesupport_fastrtps_cpp/resource/idl__dalidl_typesupport_fastrtps_cpp.hpp.em
// with input from my_package:msg/AllTypeUnder.idl
// generated code does not contain a copyright notice

#ifndef MY_PACKAGE__MSG__DETAIL__ALL_TYPE_UNDER__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define MY_PACKAGE__MSG__DETAIL__ALL_TYPE_UNDER__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include <cstddef>
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dalidl_typesupport_interface/macros.h"
#include "my_package/msg/detail/all_type_under__struct.hpp"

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

#define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package

namespace my_package
{

#define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
cdr_serialize(
  const my_package::msg::AllTypeUnder & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  my_package::msg::AllTypeUnder & ros_message);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
get_serialized_size(
  const my_package::msg::AllTypeUnder & ros_message,
  size_t current_alignment);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
max_serialized_size_AllTypeUnder(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
cdr_serialize_key(
  const my_package::msg::AllTypeUnder & ros_message,
  eprosima::fastcdr::Cdr &);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
get_serialized_size_key(
  const my_package::msg::AllTypeUnder & ros_message,
  size_t current_alignment);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
max_serialized_size_key_AllTypeUnder(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace my_package

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
const dalidl_message_type_support_t *
  DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_fastrtps_cpp, my_package, msg, AllTypeUnder)();

#ifdef __cplusplus
}
#endif

#endif  // MY_PACKAGE__MSG__DETAIL__ALL_TYPE_UNDER__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
