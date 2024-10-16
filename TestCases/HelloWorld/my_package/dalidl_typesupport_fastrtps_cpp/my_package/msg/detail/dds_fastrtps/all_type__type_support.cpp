// generated from dalidl_typesupport_fastrtps_cpp/resource/idl__type_support.cpp.em
// with input from my_package:msg/AllType.idl
// generated code does not contain a copyright notice
#include "my_package/msg/detail/all_type__dalidl_typesupport_fastrtps_cpp.hpp"
#include "my_package/msg/detail/all_type__struct.hpp"

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include "dalidl_typesupport_cpp/message_type_support.hpp"
#include "dalidl_typesupport_fastrtps_cpp/identifier.hpp"
#include "dalidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "dalidl_typesupport_fastrtps_cpp/message_type_support_decl.hpp"
#include "dalidl_typesupport_fastrtps_cpp/wstring_conversion.hpp"
#include "fastcdr/Cdr.h"


// forward declaration of message dependencies and their conversion functions
namespace my_package
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const my_package::msg::AllTypeUnder &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  my_package::msg::AllTypeUnder &);
size_t get_serialized_size(
  const my_package::msg::AllTypeUnder &,
  size_t current_alignment);
size_t
max_serialized_size_AllTypeUnder(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);
bool cdr_serialize_key(
  const my_package::msg::AllTypeUnder &,
  eprosima::fastcdr::Cdr &);
size_t get_serialized_size_key(
  const my_package::msg::AllTypeUnder &,
  size_t current_alignment);
size_t
max_serialized_size_key_AllTypeUnder(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace my_package


namespace my_package
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{


bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
cdr_serialize(
  const my_package::msg::AllType & ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Member: bo
  cdr << (ros_message.bo ? true : false);

  // Member: by
  cdr << ros_message.by;

  // Member: ch
  cdr << ros_message.ch;

  // Member: f32
  cdr << ros_message.f32;

  // Member: f64
  cdr << ros_message.f64;

  // Member: i8
  cdr << ros_message.i8;

  // Member: i16
  cdr << ros_message.i16;

  // Member: i32
  cdr << ros_message.i32;

  // Member: i64
  cdr << ros_message.i64;

  // Member: u8
  cdr << ros_message.u8;

  // Member: u16
  cdr << ros_message.u16;

  // Member: u32
  cdr << ros_message.u32;

  // Member: u64
  cdr << ros_message.u64;

  // Member: str
  cdr << ros_message.str;

  // Member: u8_arr
  {
    cdr << ros_message.u8_arr;
  }

  // Member: unbound_u8_arr
  {
    cdr << ros_message.unbound_u8_arr;
  }

  // Member: under
  my_package::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.under,
    cdr);

  return true;
}

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  my_package::msg::AllType & ros_message)
{
  // Member: bo
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message.bo = tmp ? true : false;
  }

  // Member: by
  cdr >> ros_message.by;

  // Member: ch
  cdr >> ros_message.ch;

  // Member: f32
  cdr >> ros_message.f32;

  // Member: f64
  cdr >> ros_message.f64;

  // Member: i8
  cdr >> ros_message.i8;

  // Member: i16
  cdr >> ros_message.i16;

  // Member: i32
  cdr >> ros_message.i32;

  // Member: i64
  cdr >> ros_message.i64;

  // Member: u8
  cdr >> ros_message.u8;

  // Member: u16
  cdr >> ros_message.u16;

  // Member: u32
  cdr >> ros_message.u32;

  // Member: u64
  cdr >> ros_message.u64;

  // Member: str
  cdr >> ros_message.str;

  // Member: u8_arr
  {
    cdr >> ros_message.u8_arr;
  }

  // Member: unbound_u8_arr
  {
    cdr >> ros_message.unbound_u8_arr;
  }

  // Member: under
  my_package::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.under);

  return true;
}


size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
get_serialized_size(
  const my_package::msg::AllType & ros_message,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Member: bo
  {
    size_t item_size = sizeof(ros_message.bo);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: by
  {
    size_t item_size = sizeof(ros_message.by);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: ch
  {
    size_t item_size = sizeof(ros_message.ch);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: f32
  {
    size_t item_size = sizeof(ros_message.f32);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: f64
  {
    size_t item_size = sizeof(ros_message.f64);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: i8
  {
    size_t item_size = sizeof(ros_message.i8);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: i16
  {
    size_t item_size = sizeof(ros_message.i16);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: i32
  {
    size_t item_size = sizeof(ros_message.i32);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: i64
  {
    size_t item_size = sizeof(ros_message.i64);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: u8
  {
    size_t item_size = sizeof(ros_message.u8);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: u16
  {
    size_t item_size = sizeof(ros_message.u16);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: u32
  {
    size_t item_size = sizeof(ros_message.u32);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: u64
  {
    size_t item_size = sizeof(ros_message.u64);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: str
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.str.size() + 1);

  // Member: u8_arr
  {
    size_t array_size = 5;
    size_t item_size = sizeof(ros_message.u8_arr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: unbound_u8_arr
  {
    size_t array_size = ros_message.unbound_u8_arr.size();
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    size_t item_size = sizeof(ros_message.unbound_u8_arr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: under
  current_alignment +=
    my_package::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.under, current_alignment);

  return current_alignment - initial_alignment;
}


size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
max_serialized_size_AllType(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;

  // Member: bo
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // Member: by
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // Member: ch
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // Member: f32
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // Member: f64
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // Member: i8
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // Member: i16
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // Member: i32
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // Member: i64
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // Member: u8
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // Member: u16
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // Member: u32
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // Member: u64
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // Member: str
  {
    size_t array_size = 1;
    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }
  // Member: u8_arr
  {
    size_t array_size = 5;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // Member: unbound_u8_arr
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // Member: under
  {
    size_t array_size = 1;
    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size =
        my_package::msg::typesupport_fastrtps_cpp::max_serialized_size_AllTypeUnder(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = my_package::msg::AllType;
    is_plain =
      (
      offsetof(DataType, under) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
cdr_serialize_key(
  const my_package::msg::AllType & ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Member: bo
  cdr << (ros_message.bo ? true : false);

  // Member: by
  cdr << ros_message.by;

  // Member: ch
  cdr << ros_message.ch;

  // Member: f32
  cdr << ros_message.f32;

  // Member: f64
  cdr << ros_message.f64;

  // Member: i8
  cdr << ros_message.i8;

  // Member: i16
  cdr << ros_message.i16;

  // Member: i32
  cdr << ros_message.i32;

  // Member: i64
  cdr << ros_message.i64;

  // Member: u8
  cdr << ros_message.u8;

  // Member: u16
  cdr << ros_message.u16;

  // Member: u32
  cdr << ros_message.u32;

  // Member: u64
  cdr << ros_message.u64;

  // Member: str
  cdr << ros_message.str;

  // Member: u8_arr
  {
    cdr << ros_message.u8_arr;
  }

  // Member: unbound_u8_arr
  {
    cdr << ros_message.unbound_u8_arr;
  }

  // Member: under
  my_package::msg::typesupport_fastrtps_cpp::cdr_serialize_key(
    ros_message.under,
    cdr);

  return true;
}

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
get_serialized_size_key(
  const my_package::msg::AllType & ros_message,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Member: bo
  {
    size_t item_size = sizeof(ros_message.bo);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: by
  {
    size_t item_size = sizeof(ros_message.by);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: ch
  {
    size_t item_size = sizeof(ros_message.ch);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: f32
  {
    size_t item_size = sizeof(ros_message.f32);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: f64
  {
    size_t item_size = sizeof(ros_message.f64);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: i8
  {
    size_t item_size = sizeof(ros_message.i8);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: i16
  {
    size_t item_size = sizeof(ros_message.i16);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: i32
  {
    size_t item_size = sizeof(ros_message.i32);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: i64
  {
    size_t item_size = sizeof(ros_message.i64);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: u8
  {
    size_t item_size = sizeof(ros_message.u8);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: u16
  {
    size_t item_size = sizeof(ros_message.u16);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: u32
  {
    size_t item_size = sizeof(ros_message.u32);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: u64
  {
    size_t item_size = sizeof(ros_message.u64);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: str
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.str.size() + 1);

  // Member: u8_arr
  {
    size_t array_size = 5;
    size_t item_size = sizeof(ros_message.u8_arr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: unbound_u8_arr
  {
    size_t array_size = ros_message.unbound_u8_arr.size();
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    size_t item_size = sizeof(ros_message.unbound_u8_arr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: under
  current_alignment +=
    my_package::msg::typesupport_fastrtps_cpp::get_serialized_size_key(
    ros_message.under, current_alignment);

  return current_alignment - initial_alignment;
}

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_my_package
max_serialized_size_key_AllType(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;

  // Member: bo
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: by
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: ch
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: f32
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: f64
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: i8
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: i16
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }

  // Member: i32
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: i64
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: u8
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: u16
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }

  // Member: u32
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: u64
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: str
  {
    size_t array_size = 1;
    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }

  // Member: u8_arr
  {
    size_t array_size = 5;
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: unbound_u8_arr
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: under
  {
    size_t array_size = 1;
    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size =
        my_package::msg::typesupport_fastrtps_cpp::max_serialized_size_key_AllTypeUnder(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = my_package::msg::AllType;
    is_plain =
      (
      offsetof(DataType, under) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}


static bool _AllType__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  auto typed_message =
    static_cast<const my_package::msg::AllType *>(
    untyped_ros_message);
  return cdr_serialize(*typed_message, cdr);
}

static bool _AllType__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  auto typed_message =
    static_cast<my_package::msg::AllType *>(
    untyped_ros_message);
  return cdr_deserialize(cdr, *typed_message);
}

static uint32_t _AllType__get_serialized_size(
  const void * untyped_ros_message)
{
  auto typed_message =
    static_cast<const my_package::msg::AllType *>(
    untyped_ros_message);
  return static_cast<uint32_t>(get_serialized_size(*typed_message, 0));
}

static size_t _AllType__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_AllType(full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? DALIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? DALIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : DALIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}

static message_type_support_callbacks_t _AllType__callbacks = {
  "my_package::msg",
  "AllType",
  _AllType__cdr_serialize,
  _AllType__cdr_deserialize,
  _AllType__get_serialized_size,
  _AllType__max_serialized_size,
  nullptr
};

static dalidl_message_type_support_t _AllType__handle = {
  dalidl_typesupport_fastrtps_cpp::typesupport_identifier,
  &_AllType__callbacks,
  get_message_typesupport_handle_function,
  nullptr,
  nullptr,
  nullptr,
};

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace my_package

namespace dalidl_typesupport_fastrtps_cpp
{

template<>
// DALIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_my_package
const dalidl_message_type_support_t *
get_message_type_support_handle<my_package::msg::AllType>()
{
  return &my_package::msg::typesupport_fastrtps_cpp::_AllType__handle;
}

}  // namespace dalidl_typesupport_fastrtps_cpp

#ifdef __cplusplus
extern "C"
{
#endif

const dalidl_message_type_support_t *
DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_fastrtps_cpp, my_package, msg, AllType)() {
  return &my_package::msg::typesupport_fastrtps_cpp::_AllType__handle;
}

#ifdef __cplusplus
}
#endif
