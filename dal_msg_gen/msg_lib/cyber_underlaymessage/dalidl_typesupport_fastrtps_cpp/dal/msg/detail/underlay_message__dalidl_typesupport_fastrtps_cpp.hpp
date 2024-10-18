// generated from dalidl_typesupport_fastrtps_cpp/resource/idl__dalidl_typesupport_fastrtps_cpp.hpp.em
// with input from dal:msg/UnderlayMessage.idl
// generated code does not contain a copyright notice

#ifndef DAL__MSG__DETAIL__UNDERLAY_MESSAGE__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define DAL__MSG__DETAIL__UNDERLAY_MESSAGE__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include <cstddef>
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dalidl_typesupport_interface/macros.h"
#include "dal/msg/detail/underlay_message__struct.hpp"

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

#define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal

namespace dal
{

#define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
cdr_serialize(
  const dal::msg::UnderlayMessage & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  dal::msg::UnderlayMessage & ros_message);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
get_serialized_size(
  const dal::msg::UnderlayMessage & ros_message,
  size_t current_alignment);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
max_serialized_size_UnderlayMessage(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
cdr_serialize_key(
  const dal::msg::UnderlayMessage & ros_message,
  eprosima::fastcdr::Cdr &);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
get_serialized_size_key(
  const dal::msg::UnderlayMessage & ros_message,
  size_t current_alignment);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
max_serialized_size_key_UnderlayMessage(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace dal

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
const dalidl_message_type_support_t *
  DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_fastrtps_cpp, dal, msg, UnderlayMessage)();

#ifdef __cplusplus
}
#endif

#endif  // DAL__MSG__DETAIL__UNDERLAY_MESSAGE__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
