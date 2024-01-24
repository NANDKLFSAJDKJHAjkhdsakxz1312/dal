// Copyright 2018 Open Source Robotics Foundation, Inc.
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

#ifndef DALIDL_RUNTIME_CPP__ACTION_TYPE_SUPPORT_DECL_HPP_
#define DALIDL_RUNTIME_CPP__ACTION_TYPE_SUPPORT_DECL_HPP_

#include <dal_msg/dalidl_runtime_c/action_type_support_struct.h>
#include <dal_msg/dalidl_runtime_c/visibility_control.h>

namespace dalidl_runtime_cpp
{

/// Get the action type support handle.
/**
 * Note: this is implemented by generated sources of dalidl packages.
 * \return Function handler for the action's typesupport.
 */
template<typename T>
const dalidl_action_type_support_t * get_action_type_support_handle();

}  // namespace dalidl_runtime_cpp

#endif  // DALIDL_RUNTIME_CPP__ACTION_TYPE_SUPPORT_DECL_HPP_
