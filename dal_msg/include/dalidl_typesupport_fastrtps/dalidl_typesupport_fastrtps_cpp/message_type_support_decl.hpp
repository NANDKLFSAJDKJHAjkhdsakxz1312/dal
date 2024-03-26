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

#ifndef DALIDL_TYPESUPPORT_FASTRTPS_CPP__MESSAGE_TYPE_SUPPORT_DECL_HPP_
#define DALIDL_TYPESUPPORT_FASTRTPS_CPP__MESSAGE_TYPE_SUPPORT_DECL_HPP_

// Provides the definition of the dalidl_message_type_support_t struct.
#include <dal_msg/dalidl_runtime_c/message_type_support_struct.h>
// Provides visibility macros like DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC.
#include <dalidl_typesupport_fastrtps_cpp/visibility_control.h>

namespace dalidl_typesupport_fastrtps_cpp
{

/// Get the dalidl message typesupport handler of the type.
/**
 * This is implemented in the shared library provided by this package.
 * \return The dalidl_message_type_support_t of type T.
 */
template<typename T>
DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC
const dalidl_message_type_support_t * get_message_type_support_handle();

}  // namespace dalidl_typesupport_fastrtps_cpp

#endif  // DALIDL_TYPESUPPORT_FASTRTPS_CPP__MESSAGE_TYPE_SUPPORT_DECL_HPP_
