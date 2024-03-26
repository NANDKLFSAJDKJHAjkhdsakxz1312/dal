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

// Note: migrated from dal/error_handling.c in 2017-04

#ifdef __cplusplus
extern "C"
{
#endif

#include <dcutils/error_handling.h>

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include <dcutils/allocator.h>
#include <dcutils/macros.h>
#include <dcutils/strdup.h>

// DCUTILS_REPORT_ERROR_HANDLING_ERRORS and DCUTILS_WARN_ON_TRUNCATION are set in the header below
#include "./error_handling_helpers.h"

// g_ is to global variable, as gtls_ is to global thread-local storage variable
DCUTILS_THREAD_LOCAL bool gtls_dcutils_thread_local_initialized = false;
DCUTILS_THREAD_LOCAL dcutils_error_state_t gtls_dcutils_error_state;
DCUTILS_THREAD_LOCAL bool gtls_dcutils_error_string_is_formatted = false;
DCUTILS_THREAD_LOCAL dcutils_error_string_t gtls_dcutils_error_string;
DCUTILS_THREAD_LOCAL bool gtls_dcutils_error_is_set = false;

static
bool
__same_string(const char * str1, const char * str2, size_t count)
{
  assert(NULL != str1);
  assert(NULL != str2);
  return str1 == str2 || 0 == strncmp(str1, str2, count);
}

static
void
__format_overwriting_error_state_message(
  char * buffer,
  size_t buffer_size,
  const dcutils_error_state_t * new_error_state)
{
  assert(NULL != buffer);
  assert(0 != buffer_size);
  assert(SIZE_MAX > buffer_size);
  assert(NULL != new_error_state);

  int64_t bytes_left = (int64_t)buffer_size;
  do {
    char * offset = buffer;
    size_t written = 0;

    // write the first static part of the error message
    written = __dcutils_copy_string(
      offset, (size_t)bytes_left,
      "\n"
      ">>> [dcutils|error_handling.c:" DCUTILS_STRINGIFY(__LINE__) "] dcutils_set_error_state()\n"
      "This error state is being overwritten:\n"
      "\n"
      "  '");
    offset += written;
    bytes_left -= (int64_t)written;
    if (0 >= bytes_left) {break;}

    // write the old error string
    dcutils_error_string_t old_error_string = dcutils_get_error_string();
    written = __dcutils_copy_string(offset, sizeof(old_error_string.str), old_error_string.str);
    offset += written;
    bytes_left -= (int64_t)written;
    if (0 >= bytes_left) {break;}

    // write the middle part of the state error message
    written = __dcutils_copy_string(
      offset, (size_t)bytes_left,
      "'\n"
      "\n"
      "with this new error message:\n"
      "\n"
      "  '");
    offset += written;
    bytes_left -= (int64_t)written;
    if (0 >= bytes_left) {break;}

    // format error string for new error state and write it in
    dcutils_error_string_t new_error_string = {
      .str = "\0"
    };
    __dcutils_format_error_string(&new_error_string, new_error_state);
    written = __dcutils_copy_string(offset, sizeof(new_error_string.str), new_error_string.str);
    offset += written;
    bytes_left -= (int64_t)written;
    if (0 >= bytes_left) {break;}

    // write the last part of the state error message
    written = __dcutils_copy_string(
      offset, (size_t)bytes_left,
      "'\n"
      "\n"
      "dcutils_reset_error() should be called after error handling to avoid this.\n"
      "<<<\n");
    bytes_left -= (int64_t)written;
  } while (0);

#if DCUTILS_REPORT_ERROR_HANDLING_ERRORS
  // note that due to the way truncating is done above, and the size of the
  // output buffer used with this function in dcutils_set_error_state() below,
  // this should never evaluate to true, but it's here to be defensive and try
  // to catch programming mistakes in this file earlier.
  if (0 >= bytes_left) {
    printf(
      "[dcutils|error_handling.c:" DCUTILS_STRINGIFY(__LINE__)
      "] dcutils_set_error_state() following error message was too long and will be truncated\n");
  }
#else
  (void)bytes_left;  // avoid scope could be reduced warning if in this case
#endif
}

void
dcutils_set_error_state(
  const char * error_string,
  const char * file,
  size_t line_number)
{
  dcutils_error_state_t error_state;

  if (NULL == error_string) {
#if DCUTILS_REPORT_ERROR_HANDLING_ERRORS
    printf(
      "[dcutils|error_handling.c:" DCUTILS_STRINGIFY(__LINE__)
      "] dcutils_set_error_state() given null pointer for error_string, error was not set\n");
#endif
    return;
  }

  if (NULL == file) {
#if DCUTILS_REPORT_ERROR_HANDLING_ERRORS
    printf(
      "[dcutils|error_handling.c:" DCUTILS_STRINGIFY(__LINE__)
      "] dcutils_set_error_state() given null pointer for file string, error was not set\n");
#endif
    return;
  }

  __dcutils_copy_string(error_state.message, sizeof(error_state.message), error_string);
  __dcutils_copy_string(error_state.file, sizeof(error_state.file), file);
  error_state.line_number = line_number;
#if DCUTILS_REPORT_ERROR_HANDLING_ERRORS
  // Only warn of overwritting if the new error is different from the old ones.
  size_t characters_to_compare = strnlen(error_string, DCUTILS_ERROR_MESSAGE_MAX_LENGTH);
  // assumption is that message length is <= max error string length
  static_assert(
    sizeof(gtls_dcutils_error_state.message) <= sizeof(gtls_dcutils_error_string.str),
    "expected error state's max message length to be less than or equal to error string max");
  if (
    gtls_dcutils_error_is_set &&
    !__same_string(error_string, gtls_dcutils_error_string.str, characters_to_compare) &&
    !__same_string(error_string, gtls_dcutils_error_state.message, characters_to_compare))
  {
    char output_buffer[4096];
    __format_overwriting_error_state_message(output_buffer, sizeof(output_buffer), &error_state);
    printf("%s", output_buffer);
  }
#endif
  gtls_dcutils_error_state = error_state;
  gtls_dcutils_error_string_is_formatted = false;
  gtls_dcutils_error_string = (const dcutils_error_string_t) {
    .str = "\0"
  };
  gtls_dcutils_error_is_set = true;
}


const dcutils_error_state_t *
dcutils_get_error_state(void)
{
  return &gtls_dcutils_error_state;
}

dcutils_error_string_t
dcutils_get_error_string(void)
{
  if (!gtls_dcutils_error_is_set) {
    return (dcutils_error_string_t) {"error not set"};  // NOLINT(readability/braces)
  }
  if (!gtls_dcutils_error_string_is_formatted) {
    __dcutils_format_error_string(&gtls_dcutils_error_string, &gtls_dcutils_error_state);
    gtls_dcutils_error_string_is_formatted = true;
  }
  return gtls_dcutils_error_string;
}

void
dcutils_reset_error(void)
{
  gtls_dcutils_error_state = (const dcutils_error_state_t) {
    .message = { }, .file = { }, .line_number = 0
  };  // NOLINT(readability/braces)
  gtls_dcutils_error_string_is_formatted = false;
  gtls_dcutils_error_string = (const dcutils_error_string_t) {
    .str = "\0"
  };
  gtls_dcutils_error_is_set = false;
}

#ifdef __cplusplus
}
#endif
