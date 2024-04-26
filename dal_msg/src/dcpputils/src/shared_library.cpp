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

#include <iostream>
#include <string>

#include "dcutils/error_handling.h"

#include "dcpputils/shared_library.hpp"

namespace dcpputils
{
SharedLibrary::SharedLibrary(const std::string & library_path)
{
  lib = dcutils_get_zero_initialized_shared_library();
  dcutils_ret_t ret = dcutils_load_shared_library(
    &lib,
    library_path.c_str(),
    dcutils_get_default_allocator());
  if (ret != DCUTILS_RET_OK) {
    if (ret == DCUTILS_RET_BAD_ALLOC) {
      throw std::bad_alloc();
    } else {
      std::string dcutils_error_str(dcutils_get_error_string().str);
      dcutils_reset_error();
      throw std::runtime_error{dcutils_error_str};
    }
  }
}

SharedLibrary::~SharedLibrary()
{
  if (dcutils_is_shared_library_loaded(&lib)) {
    dcutils_ret_t ret = dcutils_unload_shared_library(&lib);
    if (ret != DCUTILS_RET_OK) {
      std::cerr << dcutils_get_error_string().str << std::endl;
      dcutils_reset_error();
    }
  }
}

void SharedLibrary::unload_library()
{
  dcutils_ret_t ret = dcutils_unload_shared_library(&lib);
  if (ret != DCUTILS_RET_OK) {
    std::string dcutils_error_str(dcutils_get_error_string().str);
    dcutils_reset_error();
    throw std::runtime_error{dcutils_error_str};
  }
}

void * SharedLibrary::get_symbol(const char * symbol_name)
{
  void * lib_symbol = dcutils_get_symbol(&lib, symbol_name);

  if (!lib_symbol) {
    std::string dcutils_error_str(dcutils_get_error_string().str);
    dcutils_reset_error();
    throw std::runtime_error{dcutils_error_str};
  }
  return lib_symbol;
}

void * SharedLibrary::get_symbol(const std::string & symbol_name)
{
  return get_symbol(symbol_name.c_str());
}

bool SharedLibrary::has_symbol(const char * symbol_name)
{
  return dcutils_has_symbol(&lib, symbol_name);
}

bool SharedLibrary::has_symbol(const std::string & symbol_name)
{
  return has_symbol(symbol_name.c_str());
}

std::string SharedLibrary::get_library_path()
{
  if (lib.library_path != nullptr) {
    return std::string(lib.library_path);
  }
  throw std::runtime_error{"Library path is not defined"};
}

std::string get_platform_library_name(std::string library_name, bool debug)
{
  char library_name_platform[1024]{};
  dcutils_ret_t ret = dcutils_get_platform_library_name(
    library_name.c_str(),
    library_name_platform,
    1024,
    debug);
  if (ret != DCUTILS_RET_OK) {
    std::string dcutils_error_str(dcutils_get_error_string().str);
    dcutils_reset_error();
    throw std::runtime_error{dcutils_error_str};
  }
  return std::string(library_name_platform);
}

}  // namespace dcpputils
