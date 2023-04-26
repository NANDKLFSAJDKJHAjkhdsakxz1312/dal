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
#include "hmw/config_loader.h"
#include "hmw_cyclonedds/utils/log.hpp"
#include "hmw_cyclonedds/converter/QosConverter.hpp"

hmw_ret_t hmw_load_config_from_path(const char* path, void* config)
{
  if (path == nullptr) {
    return HMW_RETCODE_ERROR;
  }

  std::fstream fs;
  fs.open(path, std::fstream::in);
  if(!fs.is_open()) {
    fs.open(DEFAULT_CONFIG_PATH, std::fstream::out);
    fs.write(DEFAULT_CONFIG_XML_CONTENT, std::ifstream::trunc);
    path = DEFAULT_CONFIG_PATH;
  }
  fs.close();

  if (setenv("CYCLONEDDS_URI", path, 1)) {
    return HMW_RETCODE_ERROR;
  }

  return HMW_RETCODE_OK;
}