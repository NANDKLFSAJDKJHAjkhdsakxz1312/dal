// Copyright 2020 Real-Time Innovations, Inc. (RTI)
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

#ifndef RMW_CONNEXTDDS__DDS_API_HPP_
#define RMW_CONNEXTDDS__DDS_API_HPP_

#include "rmw_connextdds/static_config.hpp"
// #include "rmw_connextdds/visibility_control.h"

#if RMW_CONNEXT_DDS_API == RMW_CONNEXT_DDS_API_MICRO
#include "rmw_connextdds/dds_api_rtime.hpp"
#elif RMW_CONNEXT_DDS_API == RMW_CONNEXT_DDS_API_PRO
#include "rmw_connextdds/dds_api_ndds.hpp"
#else
#error "invalid DDS API selected"
#endif /* RMW_CONNEXT_DDS_API */

#ifndef UNUSED_ARG
#define UNUSED_ARG(arg_)        (void)(arg_)
#endif /* UNUSED_ARG */

#define RMW_CONNEXTDDS_PUBLIC

// #include "rmw/rmw.h"
#include "rmw/ret_types.h"
#include "rmw/init.h"

#include "rosidl_typesupport_cpp/message_type_support.hpp"

class RMW_Connext_MessageTypeSupport;
struct RMW_Connext_Message;

enum RMW_Connext_MessageType
{
  RMW_CONNEXT_MESSAGE_USERDATA,
  RMW_CONNEXT_MESSAGE_REQUEST,
  RMW_CONNEXT_MESSAGE_REPLY
};

RMW_CONNEXTDDS_PUBLIC extern const char * const RMW_CONNEXTDDS_ID;
extern const char * const RMW_CONNEXTDDS_SERIALIZATION_FORMAT;

bool RegisterType(
  DDS_DomainParticipant * participant,
  const rosidl_message_type_support_t * const type_supports);

bool RegisterTypeCpp(
  DDSDomainParticipant * participant,
  const rosidl_message_type_support_t * const type_supports);

#endif  // RMW_CONNEXTDDS__DDS_API_HPP_
