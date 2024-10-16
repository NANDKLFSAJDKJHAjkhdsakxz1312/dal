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

#ifdef __cplusplus
extern "C"
{
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef _WIN32
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#elif defined (_GNU_SOURCE) && !defined (__QNXNTO__)
#include <link.h>
#elif defined (__QNXNTO__)
#include <sys/link.h>
#endif
#include <dlfcn.h>
#else
// When building with MSVC 19.28.29333.0 on Windows 10 (as of 2020-11-11),
// there appears to be a problem with winbase.h (which is included by
// Windows.h).  In particular, warnings of the form:
//
// warning C5105: macro expansion producing 'defined' has undefined behavior
//
// See https://developercommunity.visualstudio.com/content/problem/695656/wdk-and-sdk-are-not-compatible-with-experimentalpr.html
// for more information.  For now disable that warning when including windows.h
#pragma warning(push)
#pragma warning(disable : 5105)
#include <windows.h>
#pragma warning(pop)
C_ASSERT(sizeof(void *) == sizeof(HINSTANCE));
#ifdef UNICODE
#error "dcutils does not support Unicode paths"
#endif
C_ASSERT(sizeof(char) == sizeof(TCHAR));
#endif  // _WIN32

#include "dcutils/error_handling.h"
#include "dcutils/macros.h"
#include "dcutils/shared_library.h"
#include "dcutils/strdup.h"

dcutils_shared_library_t
dcutils_get_zero_initialized_shared_library(void)
{
  dcutils_shared_library_t zero_initialized_shared_library;
  zero_initialized_shared_library.library_path = NULL;
  zero_initialized_shared_library.lib_pointer = NULL;
  zero_initialized_shared_library.allocator = dcutils_get_zero_initialized_allocator();
  return zero_initialized_shared_library;
}

static char *replaceSuffix(const char *str) {
  const char *fastrtps_suffix = "dalidl_typesupport_fastrtps_cpp.so";
  const char *introspection_suffix = "dalidl_typesupport_introspection_cpp.so";
  const char *fastrtps_suffix_compatible = "dalidl_typesupport_fastrtps_cpp_compatible.so";
  const char *introspection_suffix_compatible = "dalidl_typesupport_introspection_cpp_compatible.so";

  size_t str_len = strlen(str);
  size_t fastrtps_suffix_len = strlen(fastrtps_suffix);
  size_t introspection_suffix_len = strlen(introspection_suffix);
  size_t fastrtps_suffix_compatible_len = strlen(fastrtps_suffix_compatible);
  size_t introspection_suffix_compatible_len = strlen(introspection_suffix_compatible);

  if (str_len >= fastrtps_suffix_len && 
    strcmp(str + str_len - fastrtps_suffix_len, fastrtps_suffix) == 0) {
    // Replace with "dalidl_typesupport_fastrtps_cpp_compatible.so"
    size_t new_str_len = str_len - fastrtps_suffix_len + fastrtps_suffix_compatible_len;
    char *str2 = malloc(new_str_len + 1);
    if (str2 == NULL) {
        return NULL; // Memory allocation failed
    }
    memcpy(str2, str, str_len - fastrtps_suffix_len);
    memcpy(str2 + str_len - fastrtps_suffix_len, fastrtps_suffix_compatible, fastrtps_suffix_compatible_len);
    str2[new_str_len] = '\0';
    return str2;
  } else if (str_len >= introspection_suffix_len &&
            strcmp(str + str_len - introspection_suffix_len, introspection_suffix) == 0) {
    // Replace with "dalidl_typesupport_introspection_cpp_compatible.so"
    size_t new_str_len = str_len - introspection_suffix_len + introspection_suffix_compatible_len;
    char *str2 = malloc(new_str_len + 1);
    if (str2 == NULL) {
        return NULL; // Memory allocation failed
    }
    memcpy(str2, str, str_len - introspection_suffix_len);
    memcpy(str2 + str_len - introspection_suffix_len, introspection_suffix_compatible, introspection_suffix_compatible_len);
    str2[new_str_len] = '\0';
    return str2;
  } else {
      // No replacement needed, return the original string
    return (char*)str;
  }
}

dcutils_ret_t
dcutils_load_shared_library(
  dcutils_shared_library_t * lib,
  const char * library_path,
  dcutils_allocator_t allocator)
{
  DCUTILS_CAN_RETURN_WITH_ERROR_OF(DCUTILS_RET_INVALID_ARGUMENT);
  DCUTILS_CAN_RETURN_WITH_ERROR_OF(DCUTILS_RET_BAD_ALLOC);
  DCUTILS_CAN_RETURN_WITH_ERROR_OF(DCUTILS_RET_ERROR);

  DCUTILS_CHECK_ARGUMENT_FOR_NULL(lib, DCUTILS_RET_INVALID_ARGUMENT);
  DCUTILS_CHECK_ARGUMENT_FOR_NULL(library_path, DCUTILS_RET_INVALID_ARGUMENT);
  DCUTILS_CHECK_ALLOCATOR(&allocator, return DCUTILS_RET_INVALID_ARGUMENT);
  if (NULL != lib->lib_pointer) {
    DCUTILS_SET_ERROR_MSG("lib argument is not zero-initialized");
    return DCUTILS_RET_INVALID_ARGUMENT;
  }

  dcutils_ret_t ret = DCUTILS_RET_OK;
  lib->allocator = allocator;

  // Delegate library path resolution to dynamic linker.

  // Since the given library path might be relative, let the dynamic
  // linker search for the binary object in all standard locations and
  // current process space (if already loaded) first.
  // Then lookup its full path with the handle obtained.
  // See POSIX dlopen() API and Windows' LoadLibrary() API documentation
  // for further reference.
#ifndef _WIN32

  const char* env_impl = getenv("DAL_IMPLEMENTATION");
  const char* env_enable = getenv("CYBER_DAL_ENABLE");
  const char* env_msg_type = getenv("CYBER_DAL_MSG_TYPE");
  // If DAL_IMPLEMENTATION is 'fastdds' and dal is used in cyberRT, we use UnderlayMessage's lib:
  // 'libdal__dalidl_typesupport_fastrtps_cpp_compatible.so' and 
  // 'libdal__dalidl_typesupport_introspection_cpp_compatible.so'.  The shared library suffixed 
  // with '_compatible' is a shared library generated by UnderlayMessage.idl with only 4 fields. 
  // The purpose is to be compatible with the UnderlayMessage data type used by fastdds in old 
  // version cyberRT.
  if (env_enable && strcmp(env_enable, "true") == 0 &&
      env_msg_type && strcmp(env_msg_type, "UnderlayMessage") == 0 &&
      (!env_impl || (env_impl && strcmp(env_impl, "fastdds") == 0))) {
    char* library_path_compatible = replaceSuffix(library_path);
    lib->lib_pointer = dlopen(library_path_compatible, RTLD_LAZY);
    // free allocated buffer.
    if (library_path_compatible != library_path) {
      free(library_path_compatible);
    }
  } else {
    lib->lib_pointer = dlopen(library_path, RTLD_LAZY);
  }

  if (NULL == lib->lib_pointer) {
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING("dlopen error: %s", dlerror());
    return DCUTILS_RET_ERROR;
  }

#if defined(__APPLE__)
  const char * image_name = NULL;
  uint32_t image_count = _dyld_image_count();
  for (uint32_t i = 0; NULL == image_name && i < image_count; ++i) {
    // Iterate in reverse as the library is likely near the end of the list.
    const char * candidate_name = _dyld_get_image_name(image_count - i - 1);
    if (NULL == candidate_name) {
      DCUTILS_SET_ERROR_MSG("dyld image index out of range");
      ret = DCUTILS_RET_ERROR;
      goto fail;
    }
    void * handle = dlopen(candidate_name, RTLD_LAZY | RTLD_NOLOAD);
    if (handle == lib->lib_pointer) {
      image_name = candidate_name;
    }
    if (dlclose(handle) != 0) {
      DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING("dlclose error: %s", dlerror());
      ret = DCUTILS_RET_ERROR;
      goto fail;
    }
  }
  if (NULL == image_name) {
    DCUTILS_SET_ERROR_MSG("dyld image name could not be found");
    ret = DCUTILS_RET_ERROR;
    goto fail;
  }
  lib->library_path = dcutils_strdup(image_name, lib->allocator);
#elif defined(_GNU_SOURCE) && !defined(__QNXNTO__) && !defined(__ANDROID__) && !defined(__OHOS__)
  struct link_map * map = NULL;
  if (dlinfo(lib->lib_pointer, RTLD_DI_LINKMAP, &map) != 0) {
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING("dlinfo error: %s", dlerror());
    ret = DCUTILS_RET_ERROR;
    goto fail;
  }
  lib->library_path = dcutils_strdup(map->l_name, lib->allocator);
#else
  lib->library_path = dcutils_strdup(library_path, lib->allocator);
#endif
  if (NULL == lib->library_path) {
    DCUTILS_SET_ERROR_MSG("unable to allocate memory");
    ret = DCUTILS_RET_BAD_ALLOC;
    goto fail;
  }

  return DCUTILS_RET_OK;
fail:
  if (dlclose(lib->lib_pointer) != 0) {
    DCUTILS_SAFE_FWRITE_TO_STDERR_WITH_FORMAT_STRING(
      "dlclose error: %s\n", dlerror());
  }
  lib->lib_pointer = NULL;
  return ret;
#else
  HMODULE module = LoadLibrary(library_path);
  if (!module) {
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING(
      "LoadLibrary error: %lu", GetLastError());
    return DCUTILS_RET_ERROR;
  }

  for (DWORD buffer_capacity = MAX_PATH; ; buffer_capacity *= 2) {
    LPSTR buffer = lib->allocator.allocate(buffer_capacity, lib->allocator.state);
    if (NULL == buffer) {
      DCUTILS_SET_ERROR_MSG("unable to allocate memory");
      ret = DCUTILS_RET_BAD_ALLOC;
      goto fail;
    }
    DWORD buffer_size = GetModuleFileName(module, buffer, buffer_capacity);
    if (0 == buffer_size) {
      DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING(
        "GetModuleFileName error: %lu", GetLastError());
      ret = DCUTILS_RET_ERROR;
      goto fail;
    }
    if (GetLastError() == ERROR_INSUFFICIENT_BUFFER) {
      lib->allocator.deallocate(buffer, lib->allocator.state);
      continue;
    }
    lib->library_path = lib->allocator.reallocate(
      buffer, buffer_size + 1, lib->allocator.state);
    if (NULL == lib->library_path) {
      lib->library_path = buffer;
    }
    break;
  }
  lib->lib_pointer = (void *)module;

  return DCUTILS_RET_OK;
fail:
  if (!FreeLibrary(module)) {
    DCUTILS_SAFE_FWRITE_TO_STDERR_WITH_FORMAT_STRING(
      "FreeLibrary error: %lu\n", GetLastError());
  }
  return ret;
#endif  // _WIN32
}

void *
dcutils_get_symbol(const dcutils_shared_library_t * lib, const char * symbol_name)
{
  if (!lib || !lib->lib_pointer || (symbol_name == NULL)) {
    DCUTILS_SET_ERROR_MSG("invalid inputs arguments");
    return NULL;
  }

#ifndef _WIN32
  void * lib_symbol = dlsym(lib->lib_pointer, symbol_name);
  char * error = dlerror();
  if (error != NULL) {
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING(
      "Error getting the symbol '%s'. Error '%s'",
      symbol_name, error);
    return NULL;
  }
#else
  void * lib_symbol = GetProcAddress((HINSTANCE)(lib->lib_pointer), symbol_name);
  if (lib_symbol == NULL) {
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING(
      "Error getting the symbol '%s'. Error '%d'",
      symbol_name, GetLastError());
    return NULL;
  }
#endif  // _WIN32
  if (!lib_symbol) {
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING(
      "symbol '%s' does not exist in the library '%s'",
      symbol_name, lib->library_path);
    return NULL;
  }
  return lib_symbol;
}

bool
dcutils_has_symbol(const dcutils_shared_library_t * lib, const char * symbol_name)
{
  if (!lib || !lib->lib_pointer || symbol_name == NULL) {
    return false;
  }

#ifndef _WIN32
  // the correct way to test for an error is to call dlerror() to clear any old error conditions,
  // then call dlsym(), and then call dlerror() again, saving its return value into a variable,
  // and check whether this saved value is not NULL.
  dlerror(); /* Clear any existing error */
  void * lib_symbol = dlsym(lib->lib_pointer, symbol_name);
  return dlerror() == NULL && lib_symbol != 0;
#else
  void * lib_symbol = GetProcAddress((HINSTANCE)(lib->lib_pointer), symbol_name);
  return lib_symbol != NULL;
#endif  // _WIN32
}

dcutils_ret_t
dcutils_unload_shared_library(dcutils_shared_library_t * lib)
{
  DCUTILS_CHECK_ARGUMENT_FOR_NULL(lib, DCUTILS_RET_INVALID_ARGUMENT);
  DCUTILS_CHECK_ARGUMENT_FOR_NULL(lib->lib_pointer, DCUTILS_RET_INVALID_ARGUMENT);
  DCUTILS_CHECK_ARGUMENT_FOR_NULL(lib->library_path, DCUTILS_RET_INVALID_ARGUMENT);
  DCUTILS_CHECK_ALLOCATOR(&lib->allocator, return DCUTILS_RET_INVALID_ARGUMENT);

  dcutils_ret_t ret = DCUTILS_RET_OK;
#ifndef _WIN32
  // The function dlclose() returns 0 on success, and nonzero on error.
  int error_code = dlclose(lib->lib_pointer);
  if (error_code) {
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING("dlclose error: %s", dlerror());
#else
  // If the function succeeds, the return value is nonzero.
  int error_code = FreeLibrary((HINSTANCE)(lib->lib_pointer));
  if (!error_code) {
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING("FreeLibrary error: %lu", GetLastError());
#endif  // _WIN32
    ret = DCUTILS_RET_ERROR;
  }

  lib->allocator.deallocate(lib->library_path, lib->allocator.state);
  lib->library_path = NULL;
  lib->lib_pointer = NULL;
  lib->allocator = dcutils_get_zero_initialized_allocator();
  return ret;
}

dcutils_ret_t
dcutils_get_platform_library_name(
  const char * library_name,
  char * library_name_platform,
  unsigned int buffer_size,
  bool debug)
{
  DCUTILS_CHECK_ARGUMENT_FOR_NULL(library_name, DCUTILS_RET_INVALID_ARGUMENT);
  DCUTILS_CHECK_ARGUMENT_FOR_NULL(library_name_platform, DCUTILS_RET_INVALID_ARGUMENT);

  int written = 0;

#if defined(__linux__) || defined(__QNXNTO__)
  if (debug) {
    if (buffer_size >= (strlen(library_name) + 8)) {
      written = dcutils_snprintf(
        library_name_platform, strlen(library_name) + 8, "lib%sd.so", library_name);
    }
  } else {
    if (buffer_size >= (strlen(library_name) + 7)) {
      written = dcutils_snprintf(
        library_name_platform, strlen(library_name) + 7, "lib%s.so", library_name);
    }
  }
#elif __APPLE__
  if (debug) {
    if (buffer_size >= (strlen(library_name) + 11)) {
      written = dcutils_snprintf(
        library_name_platform, strlen(library_name) + 11, "lib%sd.dylib", library_name);
    }
  } else {
    if (buffer_size >= (strlen(library_name) + 10)) {
      written = dcutils_snprintf(
        library_name_platform, strlen(library_name) + 10, "lib%s.dylib", library_name);
    }
  }
#elif _WIN32
  if (debug) {
    if (buffer_size >= (strlen(library_name) + 6)) {
      written = dcutils_snprintf(
        library_name_platform, strlen(library_name) + 6, "%sd.dll", library_name);
    }
  } else {
    if (buffer_size >= (strlen(library_name) + 5)) {
      written = dcutils_snprintf(
        library_name_platform, strlen(library_name) + 5, "%s.dll", library_name);
    }
  }
#endif
  if (written <= 0) {
    DCUTILS_SET_ERROR_MSG_WITH_FORMAT_STRING(
      "failed to format library name: '%s'\n",
      library_name);
    return DCUTILS_RET_ERROR;
  }
  return DCUTILS_RET_OK;
}

bool
dcutils_is_shared_library_loaded(dcutils_shared_library_t * lib)
{
  return lib->lib_pointer != NULL;
}

#ifdef __cplusplus
}
#endif
