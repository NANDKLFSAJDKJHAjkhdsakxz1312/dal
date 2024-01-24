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

#ifndef DALIDL_RUNTIME_C__STRING_FUNCTIONS_H_
#define DALIDL_RUNTIME_C__STRING_FUNCTIONS_H_

#include <stddef.h>

#include "dal_msg/dalidl_runtime_c/string.h"
#include "dal_msg/dalidl_runtime_c/visibility_control.h"

#ifdef __cplusplus
extern "C"
{
#endif

/// Initialize a dalidl_runtime_c__String structure.
/*
 * The contents of dalidl_runtime_c__String are initialized to a single null character ('\0').
 * The string initially has size 0 and capacity 1.
 * Size represents the size of the contents of the string, while capacity represents the overall
 * storage of the string (counting the null terminator).
 * All strings must be null-terminated.
 * The dalidl_runtime_c__String structure should be deallocated using the given function
 * dalidl_runtime_c__String__fini() when it is no longer needed.
 * Calling this function with an already initialized U16 string sequence structure will leak
 * memory.
 *
 * \param[inout] str a pointer to a dalidl_runtime_c__String structure
 * \return true if successful, false if the passed string pointer is null
 *   or the memory allocation failed
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__String__init(dalidl_runtime_c__String * str);

/// Deallocate the memory of the dalidl_runtime_c__String structure.
/*
* Calling the function with an already deallocated sequence is a no-op.
*
* \param[inout] str a pointer to a dalidl_runtime_c__String structure to be finalized
*/
DALIDL_GENERATOR_C_PUBLIC
void
dalidl_runtime_c__String__fini(dalidl_runtime_c__String * str);

/// Copy dalidl_runtime_c__String structure content.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input a pointer to a dalidl_runtime_c__String structure
 *   to copy from.
 * \param[out] output a pointer to an initialized dalidl_runtime_c__String
 *   structure to copy into.
 * \return true if successful, false if either pointer is null or memory
 *   allocation fails.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__String__copy(
  const dalidl_runtime_c__String * input,
  dalidl_runtime_c__String * output);

/// Check for dalidl_runtime_c__String structure equality.
/**
 * \param[in] lhs a pointer to the left hand side of the equality operator.
 * \param[in] lhs a pointer to the right hand side of the equality operator.
 * \return true if dalidl_runtime_c__String structures are equal in size and content,
 *   otherwise false.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__String__are_equal(
  const dalidl_runtime_c__String * lhs, const dalidl_runtime_c__String * rhs);

/// Assign the c string pointer of n characters to the dalidl_runtime_c__String structure.
/*
 * \param[inout] str a pointer to a string structure
 * \param[in] value c string pointer to be assigned
 * \param[in] n size of the value string
 * \return true if successful, false if the passed string pointer is null
 *   or if the passed value pointer is null or if the size is higher than SIZE_MAX
 *   or if the memory reallocation failed.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__String__assignn(
  dalidl_runtime_c__String * str, const char * value, size_t n);

/// Assign the c string pointer to the dalidl_runtime_c__String structure.
/*
 *
 * This function is identical to dalidl_runtime_c__String__assignn() except the length of the
 * c string does not have to be given and therefore the c string must be null terminated.
 *
 * \see dalidl_runtime_c__String__assignn()
 *
 * \param[inout] str a pointer to a dalidl_runtime_c__String structure
 * \param[in] value c string pointer to be assigned
 * \return true if successful, false if the passed string pointer is null
 *   or if the passed value pointer is null or if the size is higher than SIZE_MAX
 *   or if the memory reallocation failed.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__String__assign(
  dalidl_runtime_c__String * str, const char * value);

/// Initialize a dalidl_runtime_c__String__Sequence__init structure.
/*
 * The dalidl_runtime_c__String__Sequence is initialized with the size passed to the function.
 * The dalidl_runtime_c__String__Sequence structure should be deallocated using the given function
 * dalidl_runtime_c__String__Sequence__fini() when it is no longer needed.
 * Calling this function with an already initialized U16 string sequence structure will leak
 * memory.
 *
 * \param[inout] sequence a pointer to a string sequence
 * \param[in] size represents the size of the string sequence
 * \return true if successful, false if the passed string pointer is null
 *   or the memory allocation failed
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__String__Sequence__init(
  dalidl_runtime_c__String__Sequence * sequence, size_t size);

/// Deallocate the memory of the string sequence structure.
/*
 * Calling the function with an already deallocated sequence is a no-op.
 *
 * \param[inout] sequence a pointer to a string sequence to be finalized
 */
DALIDL_GENERATOR_C_PUBLIC
void
dalidl_runtime_c__String__Sequence__fini(
  dalidl_runtime_c__String__Sequence * sequence);

/// Check for dalidl_runtime_c__String__Sequence structure equality.
/**
 * \param[in] lhs a pointer to the left hand side of the equality operator.
 * \param[in] lhs a pointer to the right hand side of the equality operator.
 * \return true if dalidl_runtime_c__String__Sequence structures are equal
 *   in size and content, otherwise false.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__String__Sequence__are_equal(
  const dalidl_runtime_c__String__Sequence * lhs,
  const dalidl_runtime_c__String__Sequence * rhs);

/// Copy dalidl_runtime_c__String__Sequence structure content.
/**
 * This functions performs a deep copy, as opposed to the shallow copy
 * that plain assignment yields.
 *
 * \param[in] input a pointer to a dalidl_runtime_c__String__Sequence
 *   structure to copy from.
 * \param[out] output a pointer to an initialized dalidl_runtime_c__String__Sequence
 *   structure to copy into.
 * \return true if successful, false if either pointer is null or memory
 *   allocation fails.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__String__Sequence__copy(
  const dalidl_runtime_c__String__Sequence * input,
  dalidl_runtime_c__String__Sequence * output);

/// Create a dalidl_runtime_c__String__Sequence structure with a specific size.
/*
 * The string sequence initially has size and capacity equal to the size argument passed to the
 * function.
 * The dalidl_runtime_c__String__Sequence structure should be deallocated using the given function
 * dalidl_runtime_c__String__Sequence__destroy() when it is no longer needed.
 *
 * \param[in] size of the desired string sequence
 * \return a string sequence if initialization was successfully, otherwise NULL.
 */
DALIDL_GENERATOR_C_PUBLIC
dalidl_runtime_c__String__Sequence *
dalidl_runtime_c__String__Sequence__create(size_t size);

/// Destroy a dalidl_runtime_c__String__Sequence structure.
/*
 * Calling the function with an already deallocated sequence is a no-op.
 *
 * \param[inout] sequence a pointer to a string sequence to be finalized
 */
DALIDL_GENERATOR_C_PUBLIC
void
dalidl_runtime_c__String__Sequence__destroy(
  dalidl_runtime_c__String__Sequence * sequence);

#ifdef __cplusplus
}
#endif

#endif  // DALIDL_RUNTIME_C__STRING_FUNCTIONS_H_
