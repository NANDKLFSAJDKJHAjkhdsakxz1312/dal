// generated from dalidl_typesupport_fastrtps_cpp/resource/idl__type_support.cpp.em
// with input from dal:msg/UnderlayMessage.idl
// generated code does not contain a copyright notice
#include "dal/msg/detail/underlay_message__dalidl_typesupport_fastrtps_cpp.hpp"
#include "dal/msg/detail/underlay_message__struct.hpp"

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

namespace dal
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{


bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
cdr_serialize(
  const dal::msg::UnderlayMessage & ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Member: timestamp
  cdr << ros_message.timestamp;

  // Member: seq
  cdr << ros_message.seq;

  // Member: data
  cdr << ros_message.data;

  // Member: datatype
  cdr << ros_message.datatype;

  // Member: seq_num
  cdr << ros_message.seq_num;

  // Member: sender_id
  cdr << ros_message.sender_id;

  // Member: spare_id
  cdr << ros_message.spare_id;

  return true;
}

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  dal::msg::UnderlayMessage & ros_message)
{
  // Member: timestamp
  cdr >> ros_message.timestamp;

  // Member: seq
  cdr >> ros_message.seq;

  // Member: data
  cdr >> ros_message.data;

  // Member: datatype
  cdr >> ros_message.datatype;

  // Member: seq_num
  cdr >> ros_message.seq_num;

  // Member: sender_id
  cdr >> ros_message.sender_id;

  // Member: spare_id
  cdr >> ros_message.spare_id;

  return true;
}


size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
get_serialized_size(
  const dal::msg::UnderlayMessage & ros_message,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Member: timestamp
  {
    size_t item_size = sizeof(ros_message.timestamp);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: seq
  {
    size_t item_size = sizeof(ros_message.seq);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: data
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.data.size() + 1);

  // Member: datatype
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.datatype.size() + 1);

  // Member: seq_num
  {
    size_t item_size = sizeof(ros_message.seq_num);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: sender_id
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.sender_id.size() + 1);

  // Member: spare_id
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.spare_id.size() + 1);

  return current_alignment - initial_alignment;
}


size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
max_serialized_size_UnderlayMessage(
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

  // Member: timestamp
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // Member: seq
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // Member: data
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
  // Member: datatype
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
  // Member: seq_num
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // Member: sender_id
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
  // Member: spare_id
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

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = dal::msg::UnderlayMessage;
    is_plain =
      (
      offsetof(DataType, spare_id) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

bool
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
cdr_serialize_key(
  const dal::msg::UnderlayMessage & ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Member: timestamp
  cdr << ros_message.timestamp;

  // Member: seq
  cdr << ros_message.seq;

  // Member: data
  cdr << ros_message.data;

  // Member: datatype
  cdr << ros_message.datatype;

  // Member: seq_num
  cdr << ros_message.seq_num;

  // Member: sender_id
  cdr << ros_message.sender_id;

  // Member: spare_id
  cdr << ros_message.spare_id;

  return true;
}

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
get_serialized_size_key(
  const dal::msg::UnderlayMessage & ros_message,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Member: timestamp
  {
    size_t item_size = sizeof(ros_message.timestamp);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: seq
  {
    size_t item_size = sizeof(ros_message.seq);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: data
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.data.size() + 1);

  // Member: datatype
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.datatype.size() + 1);

  // Member: seq_num
  {
    size_t item_size = sizeof(ros_message.seq_num);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Member: sender_id
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.sender_id.size() + 1);

  // Member: spare_id
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.spare_id.size() + 1);

  return current_alignment - initial_alignment;
}

size_t
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal
max_serialized_size_key_UnderlayMessage(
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

  // Member: timestamp
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: seq
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: data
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

  // Member: datatype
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

  // Member: seq_num
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: sender_id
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

  // Member: spare_id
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

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = dal::msg::UnderlayMessage;
    is_plain =
      (
      offsetof(DataType, spare_id) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}


static bool _UnderlayMessage__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  auto typed_message =
    static_cast<const dal::msg::UnderlayMessage *>(
    untyped_ros_message);
  return cdr_serialize(*typed_message, cdr);
}

static bool _UnderlayMessage__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  auto typed_message =
    static_cast<dal::msg::UnderlayMessage *>(
    untyped_ros_message);
  return cdr_deserialize(cdr, *typed_message);
}

static uint32_t _UnderlayMessage__get_serialized_size(
  const void * untyped_ros_message)
{
  auto typed_message =
    static_cast<const dal::msg::UnderlayMessage *>(
    untyped_ros_message);
  return static_cast<uint32_t>(get_serialized_size(*typed_message, 0));
}

static size_t _UnderlayMessage__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_UnderlayMessage(full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? DALIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? DALIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : DALIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}

static message_type_support_callbacks_t _UnderlayMessage__callbacks = {
  "dal::msg",
  "UnderlayMessage",
  _UnderlayMessage__cdr_serialize,
  _UnderlayMessage__cdr_deserialize,
  _UnderlayMessage__get_serialized_size,
  _UnderlayMessage__max_serialized_size,
  nullptr
};

static dalidl_message_type_support_t _UnderlayMessage__handle = {
  dalidl_typesupport_fastrtps_cpp::typesupport_identifier,
  &_UnderlayMessage__callbacks,
  get_message_typesupport_handle_function,
  nullptr,
  nullptr,
  nullptr,
};

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace dal

namespace dalidl_typesupport_fastrtps_cpp
{

template<>
// DALIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_dal
const dalidl_message_type_support_t *
get_message_type_support_handle<dal::msg::UnderlayMessage>()
{
  return &dal::msg::typesupport_fastrtps_cpp::_UnderlayMessage__handle;
}

}  // namespace dalidl_typesupport_fastrtps_cpp

#ifdef __cplusplus
extern "C"
{
#endif

const dalidl_message_type_support_t *
DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_fastrtps_cpp, dal, msg, UnderlayMessage)() {
  return &dal::msg::typesupport_fastrtps_cpp::_UnderlayMessage__handle;
}

#ifdef __cplusplus
}
#endif
