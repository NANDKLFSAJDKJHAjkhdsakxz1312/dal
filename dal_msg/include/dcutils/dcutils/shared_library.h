// Copyright 2020 Open Source Robotics Foundation, Inc.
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

/// \file

#ifndef DCUTILS__SHARED_LIBRARY_H_
#define DCUTILS__SHARED_LIBRARY_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <string.h>

#include "dcutils/allocator.h"
#include "dcutils/types/dcutils_ret.h"
#include "dcutils/macros.h"
// #include "dcutils/visibility_control.h"

/// Handle to a loaded shared library.
typedef struct  dcutils_shared_library_s
{
  /// The platform-specific pointer to the shared library
  void * lib_pointer;
  /// The path of the shared_library
  char * library_path;
  /// allocator
  dcutils_allocator_t allocator;
} dcutils_shared_library_t;

/// Return an empty shared library struct.
/**
 * This function returns an empty and zero initialized shared library struct.
 *
 * Example:
 *
 * ```c
 * // Do not do this:
 * // dcutils_shared_library_t foo;
 * // dcutils_ret_t ret = dcutils_load_shared_library(
 * //     &foo,
 * //    "library_name",
 * //    dcutils_get_default_allocator()); // undefined behavior!
 * // or
 * // dcutils_ret_t ret = dcutils_unload_shared_library(&foo); // undefined behavior!
 *
 * // Do this instead:
 * dcutils_shared_library_t bar = dcutils_get_zero_initialized_shared_library();
 * dcutils_load_shared_library(&bar, "library_name", dcutils_get_default_allocator()); // ok
 * void * symbol = dcutils_get_symbol(&bar, "bazinga"); // ok
 * bool is_bazinga_symbol = dcutils_has_symbol(&bar, "bazinga"); // ok
 * dcutils_ret_t ret = dcutils_unload_shared_library(&bar); // ok
 * if (ret != DCUTILS_RET_ERROR) {
 *   // error handling
 * }
 * ```
 * */

DCUTILS_WARN_UNUSED
dcutils_shared_library_t
dcutils_get_zero_initialized_shared_library(void);

/// Return shared library pointer.
/**
 * \param[inout] lib struct with the shared library pointer and shared library path name
 * \param[in] library_path string with the path of the library
 * \param[in] allocator to be used to allocate and deallocate memory
 * \return #DCUTILS_RET_OK if successful, or
 * \return #DCUTILS_RET_BAD_ALLOC if memory allocation fails, or
 * \return #DCUTILS_RET_ERROR if an unknown error occurs, or
 * \return #DCUTILS_RET_INVALID_ARGUMENT for invalid arguments.
 */

DCUTILS_WARN_UNUSED
dcutils_ret_t
dcutils_load_shared_library(
  dcutils_shared_library_t * lib,
  const char * library_path,
  dcutils_allocator_t allocator);

/// Return shared library symbol pointer.
/**
 * \param[in] lib struct with the shared library pointer and shared library path name
 * \param[in] symbol_name name of the symbol inside the shared library
 * \return shared library symbol pointer, or
 * \return `NULL` if the symbol doesn't exist.
 */

DCUTILS_WARN_UNUSED
void *
dcutils_get_symbol(const dcutils_shared_library_t * lib, const char * symbol_name);

/// Return true if the shared library contains a specific symbol name otherwise returns false.
/**
 * \param[in] lib struct with the shared library pointer and shared library path name
 * \param[in] symbol_name name of the symbol inside the shared library
 * \return `true` if the symbol exists, or
 * \return `false` otherwise.
 */

DCUTILS_WARN_UNUSED
bool
dcutils_has_symbol(const dcutils_shared_library_t * lib, const char * symbol_name);

/// Unload the shared library.
/**
 * \param[in] lib dcutils_shared_library_t to be finalized
 * \return #DCUTILS_RET_OK if successful, or
 * \return #DCUTILS_RET_INVALID_ARGUMENT for invalid arguments, or
 * \return #DCUTILS_RET_ERROR if an unknown error occurs
 */

DCUTILS_WARN_UNUSED
dcutils_ret_t
dcutils_unload_shared_library(dcutils_shared_library_t * lib);

/// Check if the library is loaded.
/**
 * This function only determines if "unload" has been called on the current shared library handle.
 * It could very well be that a second shared library handle is still open and therefore the library
 * being loaded.
 * \param[in] lib dcutils_shared_library_t  to check
 * \return `true` if library is loaded, or
 * \return `false` otherwise.
 */

DCUTILS_WARN_UNUSED
bool
dcutils_is_shared_library_loaded(dcutils_shared_library_t * lib);

/// Get the library name for the compiled platform
/**
 * \param[in] library_name library base name (without prefix and extension)
 * \param[out] library_name_platform library name for the compiled platform
 * \param[in] buffer_size size of library_name_platform buffer
 * \param[in] debug if true the library will return a debug library name, otherwise
 * it returns a normal library path
 * \return #DCUTILS_RET_OK if successful, or
 * \return #DCUTILS_RET_ERROR if an unknown error occurs
 */

DCUTILS_WARN_UNUSED
dcutils_ret_t
dcutils_get_platform_library_name(
  const char * library_name,
  char * library_name_platform,
  unsigned int buffer_size,
  bool debug);

#ifdef __cplusplus
}
#endif

#endif  // DCUTILS__SHARED_LIBRARY_H_
