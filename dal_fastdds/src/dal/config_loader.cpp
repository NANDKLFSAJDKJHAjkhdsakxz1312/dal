/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */
#include <unistd.h>
#include "dal/config_loader.h"
#include "dal_fastdds/utils/log.hpp"
#include "dal_fastdds/config_manager/ConfigManager.hpp"
#include <fastdds/dds/domain/DomainParticipantFactory.hpp>

using namespace eprosima::fastdds::dds;

dal_ret_t dal_load_config_from_path(const char* path, void* config)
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

        if (ReturnCode_t::RETCODE_OK !=
            DomainParticipantFactory::get_instance()->load_XML_profiles_file(path)) {
            LOG_INFO() << "[configloader - api mode] fastdds api call failed." << LOG_ENDL;
            break;
        }

        // if go to here, means api path takes effect.
        ConfigManager::GetInstance()->setFastddsProfilePath(path);
        ConfigManager::GetInstance()->setConfigType(
            ConfigManager::ConfigType::CONFIG_TYPE_SET_BY_API);
        LOG_INFO() << "[configloader - api mode] success, "
                   << "config file [" << path << "] takes effect." << LOG_ENDL;
        return DAL_RETCODE_OK;
    } while (true);

    ConfigManager::GetInstance()->clearSetting();
    if (ConfigManager::GetInstance()->loadConfigProfileByEnv()) {
        // if go to here, means env path takes effect.
        return DAL_RETCODE_OK;
    }

    return DAL_RETCODE_ERROR;
}