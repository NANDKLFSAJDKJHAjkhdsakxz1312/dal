// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__type_support.cpp.em
// with input from mj_interfaces:msg/Mjtype.idl
// generated code does not contain a copyright notice
#include "mj_interfaces/msg/detail/mjtype__rosidl_typesupport_fastrtps_cpp.hpp"
#include "mj_interfaces/msg/detail/mjtype__struct.hpp"

#include <limits>
#include <stdexcept>
#include <string>
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_fastrtps_cpp/identifier.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_fastrtps_cpp/wstring_conversion.hpp"
#include "fastcdr/Cdr.h"


// forward declaration of message dependencies and their conversion functions
namespace mj_interfaces
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const mj_interfaces::msg::Mjtypeunder &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  mj_interfaces::msg::Mjtypeunder &);
size_t get_serialized_size(
  const mj_interfaces::msg::Mjtypeunder &,
  size_t current_alignment);
size_t
max_serialized_size_Mjtypeunder(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace mj_interfaces


namespace mj_interfaces
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
cdr_serialize(
  const mj_interfaces::msg::Mjtype & ros_message,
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
  // Member: up_to_ten_ch_str
  cdr << ros_message.up_to_ten_ch_str;
  // Member: unbound_int_arr
  {
    cdr << ros_message.unbound_int_arr;
  }
  // Member: five_int_arr
  {
    cdr << ros_message.five_int_arr;
  }
  // Member: up_to_five_int_arr
  {
    size_t size = ros_message.up_to_five_int_arr.size();
    if (size > 5) {
      throw std::runtime_error("array size exceeds upper bound");
    }
    cdr << static_cast<uint32_t>(size);
    if (size > 0) {
      cdr.serializeArray(&(ros_message.up_to_five_int_arr[0]), size);
    }
  }
  // Member: up_to_five_unbounded_strings
  {
    size_t size = ros_message.up_to_five_unbounded_strings.size();
    if (size > 5) {
      throw std::runtime_error("array size exceeds upper bound");
    }
    cdr << static_cast<uint32_t>(size);
    for (size_t i = 0; i < size; i++) {
      cdr << ros_message.up_to_five_unbounded_strings[i];
    }
  }
  // Member: unbounded_array_of_strings_up_to_ten_characters_each
  {
    cdr << ros_message.unbounded_array_of_strings_up_to_ten_characters_each;
  }
  // Member: up_to_five_strings_up_to_ten_characters_each
  {
    size_t size = ros_message.up_to_five_strings_up_to_ten_characters_each.size();
    if (size > 5) {
      throw std::runtime_error("array size exceeds upper bound");
    }
    cdr << static_cast<uint32_t>(size);
    for (size_t i = 0; i < size; i++) {
      cdr << ros_message.up_to_five_strings_up_to_ten_characters_each[i];
    }
  }
  // Member: under
  mj_interfaces::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.under,
    cdr);
  return true;
}

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  mj_interfaces::msg::Mjtype & ros_message)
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

  // Member: up_to_ten_ch_str
  cdr >> ros_message.up_to_ten_ch_str;

  // Member: unbound_int_arr
  {
    cdr >> ros_message.unbound_int_arr;
  }

  // Member: five_int_arr
  {
    cdr >> ros_message.five_int_arr;
  }

  // Member: up_to_five_int_arr
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);
    ros_message.up_to_five_int_arr.resize(size);
    if (size > 0) {
      cdr.deserializeArray(&(ros_message.up_to_five_int_arr[0]), size);
    }
  }

  // Member: up_to_five_unbounded_strings
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);
    ros_message.up_to_five_unbounded_strings.resize(size);
    for (size_t i = 0; i < size; i++) {
      cdr >> ros_message.up_to_five_unbounded_strings[i];
    }
  }

  // Member: unbounded_array_of_strings_up_to_ten_characters_each
  {
    cdr >> ros_message.unbounded_array_of_strings_up_to_ten_characters_each;
  }

  // Member: up_to_five_strings_up_to_ten_characters_each
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);
    ros_message.up_to_five_strings_up_to_ten_characters_each.resize(size);
    for (size_t i = 0; i < size; i++) {
      cdr >> ros_message.up_to_five_strings_up_to_ten_characters_each[i];
    }
  }

  // Member: under
  mj_interfaces::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.under);

  return true;
}

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
get_serialized_size(
  const mj_interfaces::msg::Mjtype & ros_message,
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
  // Member: up_to_ten_ch_str
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.up_to_ten_ch_str.size() + 1);
  // Member: unbound_int_arr
  {
    size_t array_size = ros_message.unbound_int_arr.size();

    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    size_t item_size = sizeof(ros_message.unbound_int_arr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: five_int_arr
  {
    size_t array_size = 5;
    size_t item_size = sizeof(ros_message.five_int_arr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: up_to_five_int_arr
  {
    size_t array_size = ros_message.up_to_five_int_arr.size();
    if (array_size > 5) {
      throw std::runtime_error("array size exceeds upper bound");
    }

    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    size_t item_size = sizeof(ros_message.up_to_five_int_arr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: up_to_five_unbounded_strings
  {
    size_t array_size = ros_message.up_to_five_unbounded_strings.size();
    if (array_size > 5) {
      throw std::runtime_error("array size exceeds upper bound");
    }

    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        (ros_message.up_to_five_unbounded_strings[index].size() + 1);
    }
  }
  // Member: unbounded_array_of_strings_up_to_ten_characters_each
  {
    size_t array_size = ros_message.unbounded_array_of_strings_up_to_ten_characters_each.size();

    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        (ros_message.unbounded_array_of_strings_up_to_ten_characters_each[index].size() + 1);
    }
  }
  // Member: up_to_five_strings_up_to_ten_characters_each
  {
    size_t array_size = ros_message.up_to_five_strings_up_to_ten_characters_each.size();
    if (array_size > 5) {
      throw std::runtime_error("array size exceeds upper bound");
    }

    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        (ros_message.up_to_five_strings_up_to_ten_characters_each[index].size() + 1);
    }
  }
  // Member: under

  current_alignment +=
    mj_interfaces::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.under, current_alignment);

  return current_alignment - initial_alignment;
}

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mj_interfaces
max_serialized_size_Mjtype(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;


  // Member: bo
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: by
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: ch
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: f32
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: f64
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: i8
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: i16
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }

  // Member: i32
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: i64
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: u8
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: u16
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }

  // Member: u32
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: u64
  {
    size_t array_size = 1;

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

  // Member: up_to_ten_ch_str
  {
    size_t array_size = 1;

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        10 +
        1;
    }
  }

  // Member: unbound_int_arr
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: five_int_arr
  {
    size_t array_size = 5;

    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: up_to_five_int_arr
  {
    size_t array_size = 5;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: up_to_five_unbounded_strings
  {
    size_t array_size = 5;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }

  // Member: unbounded_array_of_strings_up_to_ten_characters_each
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        10 +
        1;
    }
  }

  // Member: up_to_five_strings_up_to_ten_characters_each
  {
    size_t array_size = 5;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        10 +
        1;
    }
  }

  // Member: under
  {
    size_t array_size = 1;


    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      current_alignment +=
        mj_interfaces::msg::typesupport_fastrtps_cpp::max_serialized_size_Mjtypeunder(
        inner_full_bounded, inner_is_plain, current_alignment);
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  return current_alignment - initial_alignment;
}

static bool _Mjtype__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  auto typed_message =
    static_cast<const mj_interfaces::msg::Mjtype *>(
    untyped_ros_message);
  return cdr_serialize(*typed_message, cdr);
}

static bool _Mjtype__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  auto typed_message =
    static_cast<mj_interfaces::msg::Mjtype *>(
    untyped_ros_message);
  return cdr_deserialize(cdr, *typed_message);
}

static uint32_t _Mjtype__get_serialized_size(
  const void * untyped_ros_message)
{
  auto typed_message =
    static_cast<const mj_interfaces::msg::Mjtype *>(
    untyped_ros_message);
  return static_cast<uint32_t>(get_serialized_size(*typed_message, 0));
}

static size_t _Mjtype__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_Mjtype(full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}

static message_type_support_callbacks_t _Mjtype__callbacks = {
  "mj_interfaces::msg",
  "Mjtype",
  _Mjtype__cdr_serialize,
  _Mjtype__cdr_deserialize,
  _Mjtype__get_serialized_size,
  _Mjtype__max_serialized_size
};

static rosidl_message_type_support_t _Mjtype__handle = {
  rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
  &_Mjtype__callbacks,
  get_message_typesupport_handle_function,
};

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace mj_interfaces

namespace rosidl_typesupport_fastrtps_cpp
{

template<>
const rosidl_message_type_support_t *
get_message_type_support_handle<mj_interfaces::msg::Mjtype>()
{
  return &mj_interfaces::msg::typesupport_fastrtps_cpp::_Mjtype__handle;
}

}  // namespace rosidl_typesupport_fastrtps_cpp

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, mj_interfaces, msg, Mjtype)() {
  return &mj_interfaces::msg::typesupport_fastrtps_cpp::_Mjtype__handle;
}

#ifdef __cplusplus
}
#endif
