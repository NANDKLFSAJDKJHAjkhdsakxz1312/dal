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

#include <cstdlib>
#include <string>
#include <unistd.h>
#include "hmw/config_loader.h"
#include "hmw_cyclonedds/utils/log.hpp"
#include "hmw_cyclonedds/converter/QosConverter.hpp"

hmw_ret_t hmw_load_config_from_path(const char* path, void* config)
{
    if (path == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "path is invalid." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    if (access(path, F_OK) != 0) {
        LOG_INFO() << "config file " << path << " not exist." << LOG_ENDL;
        return HMW_RETCODE_OK;
    }

    if (setenv("CYCLONEDDS_URI", path, 1)) {
        LOG_ERROR() << "CYCLONEDDS_URI env set fail." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    return HMW_RETCODE_OK;
}