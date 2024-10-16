// Copyright 2023 Open Source Robotics Foundation, Inc.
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

#ifndef DALIDL_RUNTIME_C__TYPE_HASH_H_
#define DALIDL_RUNTIME_C__TYPE_HASH_H_

#include <stdint.h>

#include "dcutils/allocator.h"
#include "dcutils/sha256.h"

#include "dal_msg/dalidl_runtime_c/visibility_control.h"

#define DALIDL_TYPE_HASH_VERSION_UNSET 0
#define DALIDL_TYPE_HASH_SIZE DCUTILS_SHA256_BLOCK_SIZE

#ifdef __cplusplus
extern "C"
{
#endif

/// A ROS 2 interface type hash per REP-2011 RIHS standard.
typedef struct dalidl_type_hash_s
{
  uint8_t version;
  uint8_t value[DALIDL_TYPE_HASH_SIZE];
} dalidl_type_hash_t;

/// Get a new zero-initialized type hash structure.
/**
 * Note that the version equals DALIDL_TYPE_HASH_VERSION_UNSET.
 */
DALIDL_GENERATOR_C_PUBLIC
dalidl_type_hash_t
dalidl_get_zero_initialized_type_hash(void);

/// Convert type hash to a standardized string representation.
/**
 * Follows format RIHS{version}_{value}.
 *
 * \param[in] type_hash Type hash to convert to string
 * \param[in] allocator Allocator to use for allocating string space
 * \param[out] output_string Handle to a pointer that will be set
 *   to the newly allocated null-terminated string representation.
 * \return DCUTILS_RET_INVALID_ARGUMENT if any pointer arguments are null or allocator invalid
 * \return DCUTILS_RET_BAD_ALLOC if space could not be allocated for resulting string
 * \return DCUTILS_RET_OK otherwise
 */
DALIDL_GENERATOR_C_PUBLIC
dcutils_ret_t
dalidl_stringify_type_hash(
  const dalidl_type_hash_t * type_hash,
  dcutils_allocator_t allocator,
  char ** output_string);

/// Parse a stringified type hash to a struct.
/**
 * \param[in] type_hash_string Null-terminated string with the hash representation
 * \param[out] hash_out Preallocated structure to be filled with parsed hash information.
 *   hash_out->version will be 0 if no version could be parsed,
 *   but if a version could be determined this field will be set even if an error is returned
 * \return RCTUILS_RET_INVALID_ARGUMENT on any null pointer argumunts, or malformed hash string.
 * \return DCUTILS_RET_OK otherwise
 */
DALIDL_GENERATOR_C_PUBLIC
dcutils_ret_t
dalidl_parse_type_hash_string(
  const char * type_hash_string,
  dalidl_type_hash_t * hash_out);

#ifdef __cplusplus
}
#endif

#endif  // DALIDL_RUNTIME_C__TYPE_HASH_H_
