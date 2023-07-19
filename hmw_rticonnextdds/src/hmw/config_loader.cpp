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
#include "ndds/ndds_cpp.h"
#include "hmw/config_loader.h"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/converter/QosConverter.hpp"

hmw_ret_t hmw_load_config_from_path(const char* path, void* config)
{
  if (access("./USER_QOS_PROFILES.xml", F_OK) == 0) {
    if (setenv("NDDS_USER_QOS_SET_FLAG", "1" ,0) == -1) {
      return HMW_RETCODE_ERROR;
    }
    return HMW_RETCODE_OK;
  }

  if (path == nullptr) {
    return HMW_RETCODE_ERROR;
  }
  if (access(path, F_OK) == -1) {
    return HMW_RETCODE_BAD_PARAMETER;
  }

  DDS_DomainParticipantFactoryQos factory_qos;
  DDS_ReturnCode_t retcode = DDSTheParticipantFactory->get_qos(factory_qos);
  if (retcode != DDS_RETCODE_OK) {
    return HMW_RETCODE_ERROR;
  }

  const char *url_profiles[1] = {path};
  factory_qos.profile.url_profile.from_array(url_profiles, 1);
  if (retcode != DDS_RETCODE_OK) {
    return HMW_RETCODE_ERROR;
  }
  retcode = DDSTheParticipantFactory->set_qos(factory_qos);
  if (retcode != DDS_RETCODE_OK) {
    return HMW_RETCODE_ERROR;
  }

  if (setenv("NDDS_USER_QOS_SET_FLAG", "1" ,0) == -1) {
    return HMW_RETCODE_ERROR;
  }
  return HMW_RETCODE_OK;
}
