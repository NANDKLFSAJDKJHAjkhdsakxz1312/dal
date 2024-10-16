// Copyright 2016-2018 Proyectos y Sistemas de Mantenimiento SL (eProsima).
//
// Copyright 2024, Black Sesame Technologies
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

#ifndef DAL_FASTRTPS_CPP__TYPESUPPORT_HPP_
#define DAL_FASTRTPS_CPP__TYPESUPPORT_HPP_

#include <cassert>
#include <string>

#include "dal_msg/dalidl_runtime_c/string.h"
#include "dal_msg/dalidl_runtime_c/string_functions.h"

#include "fastcdr/Cdr.h"
#include "fastcdr/FastBuffer.h"

#include "dalidl_typesupport_fastrtps_cpp/message_type_support.h"

#include "dal_fastrtps_shared_cpp/TypeSupport.hpp"

namespace dal_fastrtps_cpp
{

class TypeSupport : public dal_fastrtps_shared_cpp::TypeSupport
{
public:
  size_t getEstimatedSerializedSize(const void * ros_message, const void * impl) const override;

  bool serializeROSmessage(
    const void * ros_message, eprosima::fastcdr::Cdr & ser, const void * impl) const override;

  bool deserializeROSmessage(
    eprosima::fastcdr::Cdr & deser, void * ros_message, const void * impl) const override;


  TypeSupport();

protected:
  void set_members(const message_type_support_callbacks_t * members);

private:
  const message_type_support_callbacks_t * members_;
  bool has_data_;
};

}  // namespace dal_fastrtps_cpp

#endif  // DAL_FASTRTPS_CPP__TYPESUPPORT_HPP_
