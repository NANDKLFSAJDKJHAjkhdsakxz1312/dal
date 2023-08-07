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
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/config_manager/ConfigManager.hpp"

#include "ndds/ndds_c.h"

hmw_ret_t hmw_load_config_from_path(const char* path, void* config)
{
    (void*)config;

    do {
        if (path == nullptr) {
            LOG_INFO() << "[configloader - api mode] path is invalid." << LOG_ENDL;
            break;
        }

        if (access(path, F_OK) != 0) {
            LOG_INFO() << "[configloader - api mode] config file " << path << " not exist."
                       << LOG_ENDL;
            break;
        }

        if (setenv("NDDS_USER_QOS_SET_FLAG", "1", 1) != 0) {
            LOG_INFO() << "[configloader - api mode] NDDS_QOS_PROFILES env set fail." << LOG_ENDL;
            break;
        }

        DDS_DomainParticipantFactoryQos* r_factory_qos = new DDS_DomainParticipantFactoryQos();
        DDS_DomainParticipantFactory* factory = DDS_DomainParticipantFactory_get_instance();
        DDS_DomainParticipantFactory_get_qos(factory, r_factory_qos);

        const char* url_profiles[1] = {path};
        DDS_StringSeq_from_array(&r_factory_qos->profile.url_profile, url_profiles, 1);
        DDS_DomainParticipantFactory_set_qos(factory, r_factory_qos);

        // if go to here, means api path takes effect.
        ConfigManager::GetInstance()->setRtiddsProfilePath(path);
        ConfigManager::GetInstance()->setConfigType(
            ConfigManager::ConfigType::CONFIG_TYPE_SET_BY_API);
        LOG_INFO() << "[configloader - api mode] success, "
                   << "config file [" << path << "] takes effect." << LOG_ENDL;
        return HMW_RETCODE_OK;
    } while (true);

    ConfigManager::GetInstance()->clearSetting();
    if (ConfigManager::GetInstance()->loadConfigProfileByEnv()) {
        // if go to here, means env path takes effect.
        return HMW_RETCODE_OK;
    }

    return HMW_RETCODE_ERROR;
}
