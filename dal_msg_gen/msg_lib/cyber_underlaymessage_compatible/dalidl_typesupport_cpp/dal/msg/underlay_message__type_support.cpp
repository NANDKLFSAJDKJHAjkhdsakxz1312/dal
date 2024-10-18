// generated from dalidl_typesupport_cpp/resource/idl__type_support.cpp.em
// with input from dal:msg/UnderlayMessage.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dal/msg/detail/underlay_message__struct.hpp"
#include "dalidl_typesupport_cpp/identifier.hpp"
#include "dalidl_typesupport_cpp/message_type_support.hpp"
#include "dalidl_typesupport_c/type_support_map.h"
#include "dalidl_typesupport_cpp/message_type_support_dispatch.hpp"
#include "dalidl_typesupport_cpp/visibility_control.h"
#include "dalidl_typesupport_interface/macros.h"

namespace dal
{

namespace msg
{

namespace dalidl_typesupport_cpp
{

typedef struct _UnderlayMessage_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _UnderlayMessage_type_support_ids_t;

static const _UnderlayMessage_type_support_ids_t _UnderlayMessage_message_typesupport_ids = {
  {
    "dalidl_typesupport_fastrtps_cpp",  // ::dalidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "dalidl_typesupport_introspection_cpp",  // ::dalidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _UnderlayMessage_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _UnderlayMessage_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _UnderlayMessage_type_support_symbol_names_t _UnderlayMessage_message_typesupport_symbol_names = {
  {
    STRINGIFY(DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_fastrtps_cpp, dal, msg, UnderlayMessage)),
    STRINGIFY(DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_introspection_cpp, dal, msg, UnderlayMessage)),
  }
};

typedef struct _UnderlayMessage_type_support_data_t
{
  void * data[2];
} _UnderlayMessage_type_support_data_t;

static _UnderlayMessage_type_support_data_t _UnderlayMessage_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _UnderlayMessage_message_typesupport_map = {
  2,
  "dal",
  &_UnderlayMessage_message_typesupport_ids.typesupport_identifier[0],
  &_UnderlayMessage_message_typesupport_symbol_names.symbol_name[0],
  &_UnderlayMessage_message_typesupport_data.data[0],
};

static const dalidl_message_type_support_t UnderlayMessage_message_type_support_handle = {
  ::dalidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_UnderlayMessage_message_typesupport_map),
  ::dalidl_typesupport_cpp::get_message_typesupport_handle_function,
  nullptr,
  nullptr,
  nullptr,
};

}  // namespace dalidl_typesupport_cpp

}  // namespace msg

}  // namespace dal

namespace dalidl_typesupport_cpp
{

template<>
DALIDL_TYPESUPPORT_CPP_PUBLIC
const dalidl_message_type_support_t *
get_message_type_support_handle<dal::msg::UnderlayMessage>()
{
  return &::dal::msg::dalidl_typesupport_cpp::UnderlayMessage_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_CPP_PUBLIC
const dalidl_message_type_support_t *
DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_cpp, dal, msg, UnderlayMessage)() {
  return get_message_type_support_handle<dal::msg::UnderlayMessage>();
}

#ifdef __cplusplus
}
#endif
}  // namespace dalidl_typesupport_cpp
