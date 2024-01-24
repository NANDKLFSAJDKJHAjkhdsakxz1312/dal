// Copyright 2016 Open Source Robotics Foundation, Inc.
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

#ifndef DALIDL_TYPESUPPORT_CPP__SERVICE_TYPE_SUPPORT_HPP_
#define DALIDL_TYPESUPPORT_CPP__SERVICE_TYPE_SUPPORT_HPP_

#include <dal_msg/dalidl_runtime_c/service_type_support_struct.h>
#include <dal_msg/dalidl_runtime_c/visibility_control.h>

namespace dalidl_typesupport_cpp
{

template<typename T>
const dalidl_service_type_support_t * get_service_type_support_handle();

}  // namespace dalidl_typesupport_cpp

#endif  // DALIDL_TYPESUPPORT_CPP__SERVICE_TYPE_SUPPORT_HPP_
