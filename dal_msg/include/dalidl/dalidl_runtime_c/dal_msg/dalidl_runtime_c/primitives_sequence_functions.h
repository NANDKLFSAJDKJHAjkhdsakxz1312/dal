// Copyright 2015 Open Source Robotics Foundation, Inc.
//
// Copyleft 2024, Black Sesame Technologies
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

#ifndef DALIDL_RUNTIME_C__PRIMITIVES_SEQUENCE_FUNCTIONS_H_
#define DALIDL_RUNTIME_C__PRIMITIVES_SEQUENCE_FUNCTIONS_H_

#include <stdbool.h>
#include <stddef.h>

#include "dal_msg/dalidl_runtime_c/primitives_sequence.h"
#include "dal_msg/dalidl_runtime_c/visibility_control.h"

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * \def DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_INIT(STRUCT_NAME)
 *
 * \brief Allocate the memory for the sequence.
 *
 * Calling the function with an already allocated sequence will leak the
 * previously allocated memory.
 *
 * param sequence a pointer to a sequence struct
 * param size the number of items to allocate in the sequence, both sequence
 *   fields `size` and `capacity` are set to this parameter
 * return true if successful, false if the passed sequence pointer is null
 *   or the memory allocation failed
 */
#define DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_INIT(STRUCT_NAME) \
  /** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_INIT(STRUCT_NAME) */ \
  DALIDL_GENERATOR_C_PUBLIC \
  bool dalidl_runtime_c__ ## STRUCT_NAME ## __Sequence__init( \
    dalidl_runtime_c__ ## STRUCT_NAME ## __Sequence * sequence, size_t size);

/**
 * \def DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FINI(STRUCT_NAME)
 *
 * \brief Deallocate the memory of the sequence.
 *
 * Calling the function with an already deallocated sequence is a no-op.
 *
 * param sequence a pointer to a sequence struct
 */
#define DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FINI(STRUCT_NAME) \
  /** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FINI(STRUCT_NAME) */ \
  DALIDL_GENERATOR_C_PUBLIC \
  void dalidl_runtime_c__ ## STRUCT_NAME ## __Sequence__fini( \
    dalidl_runtime_c__ ## STRUCT_NAME ## __Sequence * sequence);

/**
 * \def DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_EQ(STRUCT_NAME)
 *
 * \brief Check for sequence equality.
 *
 * param lhs a pointer to a sequence struct
 * param rhs a pointer to another sequence struct
 */
#define DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_EQ(STRUCT_NAME) \
  /** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_EQ(STRUCT_NAME) */ \
  DALIDL_GENERATOR_C_PUBLIC \
  bool dalidl_runtime_c__ ## STRUCT_NAME ## __Sequence__are_equal( \
    const dalidl_runtime_c__ ## STRUCT_NAME ## __Sequence * lhs, \
    const dalidl_runtime_c__ ## STRUCT_NAME ## __Sequence * rhs);

/**
 * \def DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_COPY(STRUCT_NAME)
 *
 * \brief Copy the sequence.
 *
 * param input a pointer to the sequence to copy from
 * param output a pointer to an initialized sequence to copy to
 * return true if successful, false if either pointer is null or memory
 *   allocation fails.
 */
#define DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_COPY(STRUCT_NAME) \
  /** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_COPY(STRUCT_NAME) */ \
  DALIDL_GENERATOR_C_PUBLIC \
  bool dalidl_runtime_c__ ## STRUCT_NAME ## __Sequence__copy( \
    const dalidl_runtime_c__ ## STRUCT_NAME ## __Sequence * input, \
    dalidl_runtime_c__ ## STRUCT_NAME ## __Sequence * output);

/**
 * \def DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(STRUCT_NAME)
 *
 * \brief See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_INIT(STRUCT_NAME),
 * #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FINI(STRUCT_NAME),
 * #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_EQ(STRUCT_NAME), and
 * #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_COPY(STRUCT_NAME).
 */
#define DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(STRUCT_NAME) \
  DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_INIT(STRUCT_NAME) \
  DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FINI(STRUCT_NAME) \
  DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_EQ(STRUCT_NAME) \
  DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_COPY(STRUCT_NAME)

/**
 * \defgroup primitives_sequence_functions__basic_types Sequence functions for all basic types.
 */
/**@{*/
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(float)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(double)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(long_double)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(char)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(wchar)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(boolean)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(octet)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(uint8)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(int8)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(uint16)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(int16)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(uint32)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(int32)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(uint64)
DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FUNCTIONS(int64)
/**@}*/

/**
 * \defgroup primitives_sequence_functions__legacy Sequence functions for legacy types for backward compatibility.
 */
/**@{*/
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_INIT(bool) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__bool__Sequence__init(
  dalidl_runtime_c__boolean__Sequence * sequence, size_t size);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FINI(bool) */
DALIDL_GENERATOR_C_PUBLIC
void dalidl_runtime_c__bool__Sequence__fini(
  dalidl_runtime_c__boolean__Sequence * sequence);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_EQ(bool) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__bool__Sequence__are_equal(
  const dalidl_runtime_c__boolean__Sequence * lhs,
  const dalidl_runtime_c__boolean__Sequence * rhs);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_COPY(bool) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__bool__Sequence__copy(
  const dalidl_runtime_c__boolean__Sequence * input,
  dalidl_runtime_c__boolean__Sequence * output);

/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_INIT(byte) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__byte__Sequence__init(
  dalidl_runtime_c__octet__Sequence * sequence, size_t size);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FINI(byte) */
DALIDL_GENERATOR_C_PUBLIC
void dalidl_runtime_c__byte__Sequence__fini(
  dalidl_runtime_c__octet__Sequence * sequence);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_EQ(byte) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__byte__Sequence__are_equal(
  const dalidl_runtime_c__octet__Sequence * lhs,
  const dalidl_runtime_c__octet__Sequence * rhs);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_COPY(byte) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__byte__Sequence__copy(
  const dalidl_runtime_c__octet__Sequence * input,
  dalidl_runtime_c__octet__Sequence * output);

/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_INIT(float32) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__float32__Sequence__init(
  dalidl_runtime_c__float__Sequence * sequence, size_t size);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FINI(float32) */
DALIDL_GENERATOR_C_PUBLIC
void dalidl_runtime_c__float32__Sequence__fini(
  dalidl_runtime_c__float__Sequence * sequence);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_EQ(float32) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__float32__Sequence__are_equal(
  const dalidl_runtime_c__float__Sequence * lhs,
  const dalidl_runtime_c__float__Sequence * rhs);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_COPY(float32) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__float32__Sequence__copy(
  const dalidl_runtime_c__float__Sequence * input,
  dalidl_runtime_c__float__Sequence * output);

/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_INIT(float64) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__float64__Sequence__init(
  dalidl_runtime_c__double__Sequence * sequence, size_t size);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_FINI(float64) */
DALIDL_GENERATOR_C_PUBLIC
void dalidl_runtime_c__float64__Sequence__fini(
  dalidl_runtime_c__double__Sequence * sequence);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_EQ(float64) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__float64__Sequence__are_equal(
  const dalidl_runtime_c__double__Sequence * lhs,
  const dalidl_runtime_c__double__Sequence * rhs);
/** See #DALIDL_RUNTIME_C__DECLARE_PRIMITIVE_SEQUENCE_COPY(float64) */
DALIDL_GENERATOR_C_PUBLIC
bool dalidl_runtime_c__float64__Sequence__copy(
  const dalidl_runtime_c__double__Sequence * input,
  dalidl_runtime_c__double__Sequence * output);
/**@}*/

#ifdef __cplusplus
}
#endif

#endif  // DALIDL_RUNTIME_C__PRIMITIVES_SEQUENCE_FUNCTIONS_H_
