// generated from dalidl_typesupport_cpp/resource/idl__type_support.cpp.em
// with input from my_package:msg/AllTypeUnder.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "my_package/msg/detail/all_type_under__struct.hpp"
#include "dalidl_typesupport_cpp/identifier.hpp"
#include "dalidl_typesupport_cpp/message_type_support.hpp"
#include "dalidl_typesupport_c/type_support_map.h"
#include "dalidl_typesupport_cpp/message_type_support_dispatch.hpp"
#include "dalidl_typesupport_cpp/visibility_control.h"
#include "dalidl_typesupport_interface/macros.h"

namespace my_package
{

namespace msg
{

namespace dalidl_typesupport_cpp
{

typedef struct _AllTypeUnder_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _AllTypeUnder_type_support_ids_t;

static const _AllTypeUnder_type_support_ids_t _AllTypeUnder_message_typesupport_ids = {
  {
    "dalidl_typesupport_fastrtps_cpp",  // ::dalidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "dalidl_typesupport_introspection_cpp",  // ::dalidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _AllTypeUnder_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _AllTypeUnder_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _AllTypeUnder_type_support_symbol_names_t _AllTypeUnder_message_typesupport_symbol_names = {
  {
    STRINGIFY(DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_fastrtps_cpp, my_package, msg, AllTypeUnder)),
    STRINGIFY(DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_introspection_cpp, my_package, msg, AllTypeUnder)),
  }
};

typedef struct _AllTypeUnder_type_support_data_t
{
  void * data[2];
} _AllTypeUnder_type_support_data_t;

static _AllTypeUnder_type_support_data_t _AllTypeUnder_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _AllTypeUnder_message_typesupport_map = {
  2,
  "my_package",
  &_AllTypeUnder_message_typesupport_ids.typesupport_identifier[0],
  &_AllTypeUnder_message_typesupport_symbol_names.symbol_name[0],
  &_AllTypeUnder_message_typesupport_data.data[0],
};

static const dalidl_message_type_support_t AllTypeUnder_message_type_support_handle = {
  ::dalidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_AllTypeUnder_message_typesupport_map),
  ::dalidl_typesupport_cpp::get_message_typesupport_handle_function,
  nullptr,
  nullptr,
  nullptr,
};

}  // namespace dalidl_typesupport_cpp

}  // namespace msg

}  // namespace my_package

namespace dalidl_typesupport_cpp
{

template<>
DALIDL_TYPESUPPORT_CPP_PUBLIC
const dalidl_message_type_support_t *
get_message_type_support_handle<my_package::msg::AllTypeUnder>()
{
  return &::my_package::msg::dalidl_typesupport_cpp::AllTypeUnder_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_CPP_PUBLIC
const dalidl_message_type_support_t *
DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_cpp, my_package, msg, AllTypeUnder)() {
  return get_message_type_support_handle<my_package::msg::AllTypeUnder>();
}

#ifdef __cplusplus
}
#endif
}  // namespace dalidl_typesupport_cpp
