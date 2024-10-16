// DO NOT EDIT MANUALLY - this copied file managed by copy_type_description_generated_sources.bash
// generated from dalidl_generator_c/resource/idl__struct.h.em
// with input from type_description_interfaces:msg/KeyValue.idl
// generated code does not contain a copyright notice

#ifndef DALIDL_RUNTIME_C__TYPE_DESCRIPTION__KEY_VALUE__STRUCT_H_
#define DALIDL_RUNTIME_C__TYPE_DESCRIPTION__KEY_VALUE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'key'
// Member 'value'
#include "dal_msg/dalidl_runtime_c/string.h"

/// Struct defined in msg/KeyValue in the package type_description_interfaces.
/**
  * Represents an arbitrary key-value pair for application-specific information.
 */
typedef struct dalidl_runtime_c__type_description__KeyValue
{
  dalidl_runtime_c__String key;
  dalidl_runtime_c__String value;
} dalidl_runtime_c__type_description__KeyValue;

// Struct for a sequence of dalidl_runtime_c__type_description__KeyValue.
typedef struct dalidl_runtime_c__type_description__KeyValue__Sequence
{
  dalidl_runtime_c__type_description__KeyValue * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} dalidl_runtime_c__type_description__KeyValue__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // DALIDL_RUNTIME_C__TYPE_DESCRIPTION__KEY_VALUE__STRUCT_H_
