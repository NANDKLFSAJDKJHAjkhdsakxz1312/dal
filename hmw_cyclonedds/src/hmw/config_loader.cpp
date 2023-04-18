/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
*/

#include "hmw/config_loader.h"
#include "hmw_cyclonedds/utils/log.hpp"

std::string cyclonedds_profile_path = "";

hmw_ret_t hmw_load_config_from_path(const char* path, void* config)
{
    (void*)config;

    // TODO LOAD...

    cyclonedds_profile_path = std::string(path);
    return HMW_RETCODE_OK;
}