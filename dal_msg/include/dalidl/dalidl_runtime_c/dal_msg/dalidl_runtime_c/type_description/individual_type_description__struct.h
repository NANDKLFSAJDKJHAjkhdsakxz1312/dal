// DO NOT EDIT MANUALLY - this copied file managed by copy_type_description_generated_sources.bash
// generated from dalidl_generator_c/resource/idl__struct.h.em
// with input from type_description_interfaces:msg/IndividualTypeDescription.idl
// generated code does not contain a copyright notice

#ifndef DALIDL_RUNTIME_C__TYPE_DESCRIPTION__INDIVIDUAL_TYPE_DESCRIPTION__STRUCT_H_
#define DALIDL_RUNTIME_C__TYPE_DESCRIPTION__INDIVIDUAL_TYPE_DESCRIPTION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'type_name'
#include "dal_msg/dalidl_runtime_c/string.h"
// Member 'fields'
#include "dal_msg/dalidl_runtime_c/type_description/field__struct.h"

// constants for array fields with an upper bound
// type_name
enum
{
  dalidl_runtime_c__type_description__IndividualTypeDescription__type_name__MAX_STRING_SIZE = 255
};

/// Struct defined in msg/IndividualTypeDescription in the package type_description_interfaces.
/**
  * Represents a single type, without the types it references, if any.
 */
typedef struct dalidl_runtime_c__type_description__IndividualTypeDescription
{
  /// Name of the type.
  /// This is limited to 255 characters.
  /// TODO(wjwwood): this 255 character limit was chosen due to this being the limit
  ///   for DDSI-RTPS based middlewares, which is the most commonly used right now.
  ///   We lack a ROS 2 specific limit in our design documents, but we should update
  ///   this and/or link to the design doc when that is available.
  dalidl_runtime_c__String type_name;
  /// Fields of the type.
  dalidl_runtime_c__type_description__Field__Sequence fields;
} dalidl_runtime_c__type_description__IndividualTypeDescription;

// Struct for a sequence of dalidl_runtime_c__type_description__IndividualTypeDescription.
typedef struct dalidl_runtime_c__type_description__IndividualTypeDescription__Sequence
{
  dalidl_runtime_c__type_description__IndividualTypeDescription * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} dalidl_runtime_c__type_description__IndividualTypeDescription__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // DALIDL_RUNTIME_C__TYPE_DESCRIPTION__INDIVIDUAL_TYPE_DESCRIPTION__STRUCT_H_
