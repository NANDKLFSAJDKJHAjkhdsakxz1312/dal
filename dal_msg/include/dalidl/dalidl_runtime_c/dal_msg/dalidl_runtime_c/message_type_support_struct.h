// Copyright 2015-2016 Open Source Robotics Foundation, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef DALIDL_RUNTIME_C__MESSAGE_TYPE_SUPPORT_STRUCT_H_
#define DALIDL_RUNTIME_C__MESSAGE_TYPE_SUPPORT_STRUCT_H_

#include "dal_msg/dalidl_runtime_c/type_description/type_description__struct.h"
#include "dal_msg/dalidl_runtime_c/type_description/type_source__struct.h"
// #include "dal_msg/dalidl_runtime_c/type_hash.h"
#include "dal_msg/dalidl_runtime_c/visibility_control.h"
#include "dalidl_typesupport_interface/macros.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct dalidl_message_type_support_t dalidl_message_type_support_t;

typedef const dalidl_message_type_support_t * (* dalidl_message_typesupport_handle_function)(
  const dalidl_message_type_support_t *, const char *);

// typedef const dalidl_type_hash_t *
// (* dalidl_message_get_type_hash_function)(const dalidl_message_type_support_t *);

// typedef const dalidl_runtime_c__type_description__TypeDescription *
// (* dalidl_message_get_type_description_function)(const dalidl_message_type_support_t *);

// typedef const dalidl_runtime_c__type_description__TypeSource__Sequence *
// (* dalidl_message_get_type_description_sources_function)(const dalidl_message_type_support_t *);

/// Contains dalidl message type support data
struct dalidl_message_type_support_t
{
  /// String identifier for the type_support.
  const char * typesupport_identifier;
  /// Pointer to the message type support library
  const void * data;
  /// Pointer to the message type support handler function
  dalidl_message_typesupport_handle_function func;
  /// Pointer to function to get the hash of the message's description
  // dalidl_message_get_type_hash_function get_type_hash_func;
  void * get_type_hash_func;
  /// Pointer to function to get the description of the type
  // dalidl_message_get_type_description_function get_type_description_func;
  void* get_type_description_func;
  /// Pointer to function to get the text of the sources that defined the description of the type
  // dalidl_message_get_type_description_sources_function get_type_description_sources_func;
  void* get_type_description_sources_func;
};

/// Return a dalidl_message_type_support_t struct with members set to `NULL`.
DALIDL_GENERATOR_C_PUBLIC
dalidl_message_type_support_t dalidl_get_zero_initialized_message_type_support_handle(void);

/// Get the message type support handle specific to this identifier.
/**
 * The handle's message typesupport identifier function is returned or if the parameters are NULL
 * then an assert will happen.
 *
 * \param handle Handle to message type support
 * \param identifier The typesupport identifier to get the handle function for
 * \return The associated message typesupport handle function.
 */
DALIDL_GENERATOR_C_PUBLIC
const dalidl_message_type_support_t * get_message_typesupport_handle(
  const dalidl_message_type_support_t * handle, const char * identifier);

// Get the message type support handle function specific to this identifier.
/**
 * If the identifier is the same as this handle's typesupport_identifier the handle is simply
 * returned or if the parameters are NULL then an assert will happen.
 *
 * \param handle Handle to message type support
 * \param identifier The typesupport identifier to get the handle function for
 * \return if the identifier match's the handle's identifier then the handle's function
 *   is returned.
 */
DALIDL_GENERATOR_C_PUBLIC
const dalidl_message_type_support_t * get_message_typesupport_handle_function(
  const dalidl_message_type_support_t * handle, const char * identifier);

/// Get the message type support given a provided action and package.
/*
 * \param PkgName Name of the package that contains the message
 * \param MsgSubfolder name of the subfolder (for example: msg)
 * \param MsgName message name
 * \return a dalidl_message_type_support_t struct if founded, otherwise NULL.
 */
#define DALIDL_GET_MSG_TYPE_SUPPORT(PkgName, MsgSubfolder, MsgName) \
  DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME( \
    dalidl_typesupport_c, PkgName, MsgSubfolder, MsgName)()

#ifdef __cplusplus
}
#endif

#endif  // DALIDL_RUNTIME_C__MESSAGE_TYPE_SUPPORT_STRUCT_H_
