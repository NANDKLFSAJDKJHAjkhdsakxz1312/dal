// generated from dalidl_typesupport_fastrtps_cpp/resource/idl__dalidl_typesupport_fastrtps_cpp.hpp.em
// with input from mj_interfaces:msg/Mjtypeunder.idl
// generated code does not contain a copyright notice

#ifndef MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include <cstddef>
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dalidl_typesupport_interface/macros.h"
#include "mj_interfaces/msg/detail/mjtypeunder__struct.hpp"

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

#define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces

namespace mj_interfaces
{

#define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
cdr_serialize(
  const mj_interfaces::msg::Mjtypeunder & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  mj_interfaces::msg::Mjtypeunder & ros_message);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
get_serialized_size(
  const mj_interfaces::msg::Mjtypeunder & ros_message,
  size_t current_alignment);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
max_serialized_size_Mjtypeunder(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
cdr_serialize_key(
  const mj_interfaces::msg::Mjtypeunder & ros_message,
  eprosima::fastcdr::Cdr &);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
get_serialized_size_key(
  const mj_interfaces::msg::Mjtypeunder & ros_message,
  size_t current_alignment);

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
max_serialized_size_key_Mjtypeunder(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace mj_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
const dalidl_message_type_support_t *
  DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_fastrtps_cpp, mj_interfaces, msg, Mjtypeunder)();

#ifdef __cplusplus
}
#endif

#endif  // MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__DALIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
