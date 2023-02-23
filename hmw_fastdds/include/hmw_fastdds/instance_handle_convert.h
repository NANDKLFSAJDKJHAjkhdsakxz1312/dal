/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#ifndef __INSTANCE_HANDLE_CONVERT_H__
#define __INSTANCE_HANDLE_CONVERT_H__

#include "hmw/ret_type.h"
#include "hmw/instance_handle.h"

#include <fastdds/dds/common/InstanceHandle.hpp>

using namespace eprosima::fastdds::dds;

hmw_ret_t
hmw_convert_instance_handle_from_hmw_to_fastdds(
    hmw_instance_handle_t * h_ins, InstanceHandle_t * f_ins);

hmw_ret_t
hmw_convert_instance_handle_from_fastdds_to_hmw(
    InstanceHandle_t * f_ins, hmw_instance_handle_t * h_ins);

#endif  // __INSTANCE_HANDLE_CONVERT_H__