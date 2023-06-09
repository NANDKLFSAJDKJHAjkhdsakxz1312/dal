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
#include <fstream>
#include <string>
#include <unistd.h>
#include "hmw/config_loader.h"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/converter/QosConverter.hpp"

// #define DEFAULT_CONFIG_PATH "/usr/bin/cyber/conf/NDDS_QOS_PROFILES.xml"

hmw_ret_t hmw_load_config_from_path(const char* path, void* config)
{
  if (path == nullptr) {
    return HMW_RETCODE_ERROR;
  }
  if (access(path, F_OK) == -1) {
    return HMW_RETCODE_BAD_PARAMETER;
  }
  if (setenv("NDDS_QOS_PROFILES", path ,0) == -1) {
    return HMW_RETCODE_ERROR;
  }
  return HMW_RETCODE_OK;
}