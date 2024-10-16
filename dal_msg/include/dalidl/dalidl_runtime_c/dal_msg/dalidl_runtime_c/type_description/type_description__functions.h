// DO NOT EDIT MANUALLY - this copied file managed by copy_type_description_generated_sources.bash
// generated from dalidl_generator_c/resource/idl__functions.h.em
// with input from type_description_interfaces:msg/TypeDescription.idl
// generated code does not contain a copyright notice

#ifndef DALIDL_RUNTIME_C__TYPE_DESCRIPTION__TYPE_DESCRIPTION__FUNCTIONS_H_
#define DALIDL_RUNTIME_C__TYPE_DESCRIPTION__TYPE_DESCRIPTION__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "dal_msg/dalidl_runtime_c/action_type_support_struct.h"
#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dal_msg/dalidl_runtime_c/service_type_support_struct.h"
#include "dal_msg/dalidl_runtime_c/type_hash.h"
#include "dal_msg/dalidl_runtime_c/visibility_control.h"

#include "dal_msg/dalidl_runtime_c/type_description/type_description__struct.h"

/// Initialize msg/TypeDescription message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * dalidl_runtime_c__type_description__TypeDescription
 * )) before or use
 * dalidl_runtime_c__type_description__TypeDescription__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__type_description__TypeDescription__init(dalidl_runtime_c__type_description__TypeDescription * msg);

/// Finalize msg/TypeDescription message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
DALIDL_GENERATOR_C_PUBLIC
void
dalidl_runtime_c__type_description__TypeDescription__fini(dalidl_runtime_c__type_description__TypeDescription * msg);

/// Create msg/TypeDescription message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * dalidl_runtime_c__type_description__TypeDescription__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
DALIDL_GENERATOR_C_PUBLIC
dalidl_runtime_c__type_description__TypeDescription *
dalidl_runtime_c__type_description__TypeDescription__create();

/// Destroy msg/TypeDescription message.
/**
 * It calls
 * dalidl_runtime_c__type_description__TypeDescription__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
DALIDL_GENERATOR_C_PUBLIC
void
dalidl_runtime_c__type_description__TypeDescription__destroy(dalidl_runtime_c__type_description__TypeDescription * msg);

/// Check for msg/TypeDescription message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__type_description__TypeDescription__are_equal(const dalidl_runtime_c__type_description__TypeDescription * lhs, const dalidl_runtime_c__type_description__TypeDescription * rhs);

/// Copy a msg/TypeDescription message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__type_description__TypeDescription__copy(
  const dalidl_runtime_c__type_description__TypeDescription * input,
  dalidl_runtime_c__type_description__TypeDescription * output);

/// Retrieve pointer to the hash of the description of this type.
DALIDL_GENERATOR_C_PUBLIC
const dalidl_type_hash_t *
dalidl_runtime_c__type_description__TypeDescription__get_type_hash(
  const dalidl_message_type_support_t * type_support);

/// Retrieve pointer to the description of this type.
DALIDL_GENERATOR_C_PUBLIC
const dalidl_runtime_c__type_description__TypeDescription *
dalidl_runtime_c__type_description__TypeDescription__get_type_description(
  const dalidl_message_type_support_t * type_support);

/// Retrieve pointer to the single raw source text that defined this type.
DALIDL_GENERATOR_C_PUBLIC
const dalidl_runtime_c__type_description__TypeSource *
dalidl_runtime_c__type_description__TypeDescription__get_individual_type_description_source(
  const dalidl_message_type_support_t * type_support);

/// Retrieve pointer to the recursive raw sources that defined the description of this type.
DALIDL_GENERATOR_C_PUBLIC
const dalidl_runtime_c__type_description__TypeSource__Sequence *
dalidl_runtime_c__type_description__TypeDescription__get_type_description_sources(
  const dalidl_message_type_support_t * type_support);

/// Initialize array of msg/TypeDescription messages.
/**
 * It allocates the memory for the number of elements and calls
 * dalidl_runtime_c__type_description__TypeDescription__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__type_description__TypeDescription__Sequence__init(dalidl_runtime_c__type_description__TypeDescription__Sequence * array, size_t size);

/// Finalize array of msg/TypeDescription messages.
/**
 * It calls
 * dalidl_runtime_c__type_description__TypeDescription__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
DALIDL_GENERATOR_C_PUBLIC
void
dalidl_runtime_c__type_description__TypeDescription__Sequence__fini(dalidl_runtime_c__type_description__TypeDescription__Sequence * array);

/// Create array of msg/TypeDescription messages.
/**
 * It allocates the memory for the array and calls
 * dalidl_runtime_c__type_description__TypeDescription__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
DALIDL_GENERATOR_C_PUBLIC
dalidl_runtime_c__type_description__TypeDescription__Sequence *
dalidl_runtime_c__type_description__TypeDescription__Sequence__create(size_t size);

/// Destroy array of msg/TypeDescription messages.
/**
 * It calls
 * dalidl_runtime_c__type_description__TypeDescription__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
DALIDL_GENERATOR_C_PUBLIC
void
dalidl_runtime_c__type_description__TypeDescription__Sequence__destroy(dalidl_runtime_c__type_description__TypeDescription__Sequence * array);

/// Check for msg/TypeDescription message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__type_description__TypeDescription__Sequence__are_equal(const dalidl_runtime_c__type_description__TypeDescription__Sequence * lhs, const dalidl_runtime_c__type_description__TypeDescription__Sequence * rhs);

/// Copy an array of msg/TypeDescription messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
DALIDL_GENERATOR_C_PUBLIC
bool
dalidl_runtime_c__type_description__TypeDescription__Sequence__copy(
  const dalidl_runtime_c__type_description__TypeDescription__Sequence * input,
  dalidl_runtime_c__type_description__TypeDescription__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // DALIDL_RUNTIME_C__TYPE_DESCRIPTION__TYPE_DESCRIPTION__FUNCTIONS_H_
