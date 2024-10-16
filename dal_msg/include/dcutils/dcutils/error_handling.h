// Copyright 2014 Open Source Robotics Foundation, Inc.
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

/// \file

#ifndef DCUTILS__ERROR_HANDLING_H_
#define DCUTILS__ERROR_HANDLING_H_

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef __STDC_WANT_LIB_EXT1__
#define __STDC_WANT_LIB_EXT1__ 1  // indicate we would like strnlen_s if available
#endif
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dcutils/allocator.h"
#include "dcutils/macros.h"
#include "dcutils/snprintf.h"
#include "dcutils/types/dcutils_ret.h"
// #include "dcutils/visibility_control.h"

#ifdef __STDC_LIB_EXT1__
/// Write the given msg out to stderr, limiting the buffer size in the `fwrite`.
/**
 * This ensures that there is an upper bound to a buffer overrun if `msg` is
 * non-null terminated.
 */
#define DCUTILS_SAFE_FWRITE_TO_STDERR(msg) \
  do {fwrite(msg, sizeof(char), strnlen_s(msg, 4096), stderr);} while (0)
#else
/// Write the given msg out to stderr.
#define DCUTILS_SAFE_FWRITE_TO_STDERR(msg) \
  do {fwrite(msg, sizeof(char), strlen(msg), stderr);} while (0)
#endif

/// Set the error message to stderr using a format string and format arguments.
/**
 * This function sets the error message to stderr using the given format string.
 * The resulting formatted string is silently truncated at
 * DCUTILS_ERROR_MESSAGE_MAX_LENGTH.
 *
 * \param[in] format_string The string to be used as the format of the error message.
 * \param[in] ... Arguments for the format string.
 */
#define DCUTILS_SAFE_FWRITE_TO_STDERR_WITH_FORMAT_STRING(format_string, ...) \
  do { \
    char output_msg[DCUTILS_ERROR_MESSAGE_MAX_LENGTH]; \
    int ret = dcutils_snprintf(output_msg, sizeof(output_msg), format_string, __VA_ARGS__); \
    if (ret < 0) { \
      DCUTILS_SAFE_FWRITE_TO_STDERR("Failed to call snprintf for error message formatting\n"); \
    } else { \
      DCUTILS_SAFE_FWRITE_TO_STDERR(output_msg); \
    } \
  } while (0)

/// The maximum length a formatted number is allowed to have.
#define DCUTILS_ERROR_STATE_LINE_NUMBER_STR_MAX_LENGTH 20  // "18446744073709551615"

/// The maximum number of formatting characters allowed.
#define DCUTILS_ERROR_FORMATTING_CHARACTERS 6  // ', at ' + ':'

/// The maximum formatted string length.
#define DCUTILS_ERROR_MESSAGE_MAX_LENGTH 1024

/// The maximum length for user defined error message
/**
 * Remember that "chained" errors will include previously specified file paths
 * e.g. "some error, at /path/to/a.c:42, at /path/to/b.c:42"
 */
#define DCUTILS_ERROR_STATE_MESSAGE_MAX_LENGTH 768

/// The calculated maximum length for the filename.
/**
 * With DCUTILS_ERROR_STATE_MESSAGE_MAX_LENGTH = 768, DCUTILS_ERROR_STATE_FILE_MAX_LENGTH == 229
 */
#define DCUTILS_ERROR_STATE_FILE_MAX_LENGTH ( \
    DCUTILS_ERROR_MESSAGE_MAX_LENGTH - \
    DCUTILS_ERROR_STATE_MESSAGE_MAX_LENGTH - \
    DCUTILS_ERROR_STATE_LINE_NUMBER_STR_MAX_LENGTH - \
    DCUTILS_ERROR_FORMATTING_CHARACTERS - \
    1)

/// Struct wrapping a fixed-size c string used for returning the formatted error string.
typedef struct dcutils_error_string_s
{
  /// The fixed-size C string used for returning the formatted error string.
  char str[DCUTILS_ERROR_MESSAGE_MAX_LENGTH];
} dcutils_error_string_t;

/// Struct which encapsulates the error state set by DCUTILS_SET_ERROR_MSG().
typedef struct dcutils_error_state_s
{
  /// User message storage, limited to DCUTILS_ERROR_STATE_MESSAGE_MAX_LENGTH characters.
  char message[DCUTILS_ERROR_STATE_MESSAGE_MAX_LENGTH];
  /// File name, limited to what's left from DCUTILS_ERROR_STATE_MAX_SIZE characters
  /// after subtracting storage for others.
  char file[DCUTILS_ERROR_STATE_FILE_MAX_LENGTH];
  /// Line number of error.
  uint64_t line_number;
} dcutils_error_state_t;

// make sure our math is right...
#if __STDC_VERSION__ >= 201112L
static_assert(
  sizeof(dcutils_error_string_t) == (
    DCUTILS_ERROR_STATE_MESSAGE_MAX_LENGTH +
    DCUTILS_ERROR_STATE_FILE_MAX_LENGTH +
    DCUTILS_ERROR_STATE_LINE_NUMBER_STR_MAX_LENGTH +
    DCUTILS_ERROR_FORMATTING_CHARACTERS +
    1 /* null terminating character */),
  "Maximum length calculations incorrect");
#endif

/// Set the error message, as well as the file and line on which it occurred.
/**
 * This is not meant to be used directly, but instead via the
 * DCUTILS_SET_ERROR_MSG(msg) macro.
 *
 * The error_msg parameter is copied into the internal error storage and must
 * be null terminated.
 * The file parameter is copied into the internal error storage and must
 * be null terminated.
 *
 * \param[in] error_string The error message to set.
 * \param[in] file The path to the file in which the error occurred.
 * \param[in] line_number The line number on which the error occurred.
 */

void
dcutils_set_error_state(const char * error_string, const char * file, size_t line_number);

/// Check an argument for a null value.
/**
 * If the argument's value is `NULL`, set the error message saying so and
 * return the `error_return_type`.
 *
 * \param[in] argument The argument to test.
 * \param[in] error_return_type The type to return if the argument is `NULL`.
 */
#define DCUTILS_CHECK_ARGUMENT_FOR_NULL(argument, error_return_type) \
  DCUTILS_CHECK_FOR_NULL_WITH_MSG( \
    argument, #argument " argument is null", \
    return error_return_type)

/// Check a value for null, with an error message and error statement.
/**
 * If `value` is `NULL`, the error statement will be evaluated after
 * setting the error message.
 *
 * \param[in] value The value to test.
 * \param[in] msg The error message if `value` is `NULL`.
 * \param[in] error_statement The statement to evaluate if `value` is `NULL`.
 */
#define DCUTILS_CHECK_FOR_NULL_WITH_MSG(value, msg, error_statement) \
  do { \
    if (NULL == value) { \
      DCUTILS_SET_ERROR_MSG(msg); \
      error_statement; \
    } \
  } while (0)

/// Set the error message, as well as append the current file and line number.
/**
 * If an error message was previously set, and dcutils_reset_error() was not called
 * afterwards, and this library was built with DCUTILS_REPORT_ERROR_HANDLING_ERRORS
 * turned on, then the previously set error message will be printed to stderr.
 * Error state storage is thread local and so all error related functions are
 * also thread local.
 *
 * \param[in] msg The error message to be set.
 */
#define DCUTILS_SET_ERROR_MSG(msg) \
  do {dcutils_set_error_state(msg, __FILE__, __LINE__);} while (0)

/// Set the error message using a format string and format arguments.
/**
 * This function sets the error message using the given format string.
 * The resulting formatted string is silently truncated at
 * DCUTILS_ERROR_MESSAGE_MAX_LENGTH.
 *
 * \param[in] format_string The string to be used as the format of the error message.
 * \param[in] ... Arguments for the format string.
 */
#define DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING(format_string, ...) \
  do { \
    char output_msg[DCUTILS_ERROR_MESSAGE_MAX_LENGTH]; \
    int ret = dcutils_snprintf(output_msg, sizeof(output_msg), format_string, __VA_ARGS__); \
    if (ret < 0) { \
      DCUTILS_SAFE_FWRITE_TO_STDERR("Failed to call snprintf for error message formatting\n"); \
    } else { \
      DCUTILS_SET_ERROR_MSG(output_msg); \
    } \
  } while (0)


/// Return an dcutils_error_state_t which was set with dcutils_set_error_state().
/**
 * The returned pointer will be NULL if no error has been set in this thread.
 *
 * The returned pointer is valid until DCUTILS_SET_ERROR_MSG, dcutils_set_error_state,
 * or dcutils_reset_error are called in the same thread.
 *
 * \return A pointer to the current error state struct.
 */
// 
// DCUTILS_WARN_UNUSED
// const dcutils_error_state_t *
// dcutils_get_error_state(void);

/// Return the error message followed by `, at <file>:<line>` if set, else "error not set".
/**
 * This function is "safe" because it returns a copy of the current error
 * string or one containing the string "error not set" if no error was set.
 * This ensures that the copy is owned by the calling thread and is therefore
 * never invalidated by other error handling calls, and that the C string
 * inside is always valid and null terminated.
 *
 * \return The current error string, with file and line number, or "error not set" if not set.
 */

DCUTILS_WARN_UNUSED
dcutils_error_string_t
dcutils_get_error_string(void);

/// Reset the error state by clearing any previously set error state.

void
dcutils_reset_error(void);

/// Set the error message using DCUTILS_SET_ERROR_MSG and append the previous error.
/**
 * If there is no previous error, has same behavior as DCUTILS_SET_ERROR_MSG.
 * \param[in] msg The error message to be set.
 */
#define DCUTILS_SET_ERROR_MSG_AND_APPEND_PREV_ERROR(msg) \
  do { \
    dcutils_error_string_t error_string = dcutils_get_error_string(); \
    dcutils_reset_error(); \
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING( \
      DCUTILS_EXPAND(msg ": %s"), error_string.str); \
  } while (0)

/// Set the error message with DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING and append the previous
/// error.
/**
 * This function sets the error message using the given format string, and appends and resets the
 * latest error string.
 * The resulting formatted string is silently truncated at DCUTILS_ERROR_MESSAGE_MAX_LENGTH.
 *
 * If there is no previous error, has same behavior as DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING.
 *
 * \param[in] format_string The string to be used as the format of the error message.
 * \param[in] ... Arguments for the format string.
 */
#define DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING_AND_APPEND_PREV_ERROR(format_string, ...) \
  do { \
    dcutils_error_string_t error_string = dcutils_get_error_string(); \
    dcutils_reset_error(); \
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING( \
      DCUTILS_EXPAND(format_string ": %s"), __VA_ARGS__, error_string.str); \
  } while (0)

/// Write the given msg out to stderr, limiting the buffer size in the `fwrite`, appending the
/// previous error.
/**
 * This will reset the previous error, if it exists.
 * If there is no previous error, has same behavior as DCUTILS_SAFE_FWRITE_TO_STDERR.
 */
#define DCUTILS_SAFE_FWRITE_TO_STDERR_AND_APPEND_PREV_ERROR(msg) \
  do { \
    dcutils_error_string_t error_string = dcutils_get_error_string(); \
    dcutils_reset_error(); \
    DCUTILS_SAFE_FWRITE_TO_STDERR(msg); \
    DCUTILS_SAFE_FWRITE_TO_STDERR_WITH_FORMAT_STRING(": %s", error_string.str); \
  } while (0)

/// Set the error message to stderr using a format string and format arguments, appending the
/// previous error.
/**
 * This function sets the error message to stderr using the given format string, appending and
 * resetting the previous error.
 * The resulting formatted string is silently truncated at DCUTILS_ERROR_MESSAGE_MAX_LENGTH.
 *
 * This will reset the previous error, if it exists.
 * If there is no previous error, has same behavior as
 * DCUTILS_SAFE_FWRITE_TO_STDERR_WITH_FORMAT_STRING.
 *
 * \param[in] format_string The string to be used as the format of the error message.
 * \param[in] ... Arguments for the format string.
 */
#define DCUTILS_SAFE_FWRITE_TO_STDERR_WITH_FORMAT_STRING_AND_APPEND_PREV_ERROR(format_string, ...) \
  do { \
    dcutils_error_string_t error_string = dcutils_get_error_string(); \
    dcutils_reset_error(); \
    DCUTILS_SAFE_FWRITE_TO_STDERR_WITH_FORMAT_STRING(format_string, __VA_ARGS__); \
    DCUTILS_SAFE_FWRITE_TO_STDERR_WITH_FORMAT_STRING(": %s", error_string.str); \
  } while (0)


#ifdef __cplusplus
}
#endif

#endif  // DCUTILS__ERROR_HANDLING_H_
