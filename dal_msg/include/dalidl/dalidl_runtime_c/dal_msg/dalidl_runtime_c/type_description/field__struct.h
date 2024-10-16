// DO NOT EDIT MANUALLY - this copied file managed by copy_type_description_generated_sources.bash
// generated from dalidl_generator_c/resource/idl__struct.h.em
// with input from type_description_interfaces:msg/Field.idl
// generated code does not contain a copyright notice

#ifndef DALIDL_RUNTIME_C__TYPE_DESCRIPTION__FIELD__STRUCT_H_
#define DALIDL_RUNTIME_C__TYPE_DESCRIPTION__FIELD__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'name'
// Member 'default_value'
#include "dal_msg/dalidl_runtime_c/string.h"
// Member 'type'
#include "dal_msg/dalidl_runtime_c/type_description/field_type__struct.h"

/// Struct defined in msg/Field in the package type_description_interfaces.
/**
  * Represents a single field in a type.
 */
typedef struct dalidl_runtime_c__type_description__Field
{
  /// Name of the field.
  dalidl_runtime_c__String name;
  /// Type of the field, including details about the type like length, nested name, etc.
  dalidl_runtime_c__type_description__FieldType type;
  /// Literal default value of the field as a string, as it appeared in the original
  /// message description file, whether that be .msg/.srv/.action or .idl.
  dalidl_runtime_c__String default_value;
} dalidl_runtime_c__type_description__Field;

// Struct for a sequence of dalidl_runtime_c__type_description__Field.
typedef struct dalidl_runtime_c__type_description__Field__Sequence
{
  dalidl_runtime_c__type_description__Field * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} dalidl_runtime_c__type_description__Field__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // DALIDL_RUNTIME_C__TYPE_DESCRIPTION__FIELD__STRUCT_H_
