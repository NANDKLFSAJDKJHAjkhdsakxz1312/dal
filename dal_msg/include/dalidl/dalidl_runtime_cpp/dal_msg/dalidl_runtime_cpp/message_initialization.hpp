// Copyright 2017 Open Source Robotics Foundation, Inc.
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

#ifndef DALIDL_RUNTIME_CPP__MESSAGE_INITIALIZATION_HPP_
#define DALIDL_RUNTIME_CPP__MESSAGE_INITIALIZATION_HPP_

#include <dal_msg/dalidl_runtime_c/message_initialization.h>

namespace dalidl_runtime_cpp
{

/// Enum utilized in dalidl generated sources for describing how members are initialized.
/**
 * See the documentation for the `dalidl_runtime_c__message_initialization` enum for more information.
 */
enum class MessageInitialization
{
  ALL = DALIDL_RUNTIME_C_MSG_INIT_ALL,
  SKIP = DALIDL_RUNTIME_C_MSG_INIT_SKIP,
  ZERO = DALIDL_RUNTIME_C_MSG_INIT_ZERO,
  DEFAULTS_ONLY = DALIDL_RUNTIME_C_MSG_INIT_DEFAULTS_ONLY,
};

}  // namespace dalidl_runtime_cpp

#endif  // DALIDL_RUNTIME_CPP__MESSAGE_INITIALIZATION_HPP_
