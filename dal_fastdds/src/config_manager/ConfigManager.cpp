/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/config_manager/ConfigManager.hpp"
#include <fastdds/dds/domain/DomainParticipantFactory.hpp>

using namespace eprosima::fastdds::dds;

ConfigManager* ConfigManager::GetInstance()
{
    static ConfigManager instance;
    return &instance;
}

bool ConfigManager::loadConfigProfileByEnv()
{
    const char* path = getenv(DAL_CONFIG_FILE_PATH_ENV);
    if (!path || std::string(path).empty())
        return false;

    std::string pathStr = path;

    if (pathStr.empty()) {
        LOG_INFO() << "[configloader - env mode] env " << DAL_CONFIG_FILE_PATH_ENV << " is empty."
                   << LOG_ENDL;
        LOG_INFO() << "[configloader - code mode] success, "
                   << "no config file take effects." << LOG_ENDL;
        clearSetting();
        return false;
    }

    if (access(pathStr.c_str(), F_OK) != 0) {
        LOG_INFO() << "[configloader - env mode] config file " << pathStr << " not exist."
                   << LOG_ENDL;
        LOG_INFO() << "[configloader - code mode] success, "
                   << "no config file take effects." << LOG_ENDL;
        clearSetting();
        return false;
    }

    if (ReturnCode_t::RETCODE_OK !=
        DomainParticipantFactory::get_instance()->load_XML_profiles_file(pathStr)) {
        LOG_INFO() << "[configloader - env mode] fastdds api call failed." << LOG_ENDL;
        LOG_INFO() << "[configloader - code mode] success, "
                   << "no config file take effects." << LOG_ENDL;
        clearSetting();
        return false;
    }

    setConfigType(CONFIG_TYPE_SET_BY_ENV);
    setFastddsProfilePath(pathStr);
    LOG_INFO() << "[configloader - env mode] success, "
               << "config file [" << pathStr << "] takes effect." << LOG_ENDL;
    return true;
}

void ConfigManager::setConfigType(ConfigManager::ConfigType type)
{
    config_type_ = type;
}

ConfigManager::ConfigType ConfigManager::getConfigType()
{
    return config_type_;
}

void ConfigManager::setFastddsProfilePath(const std::string path)
{
    fastdds_profile_path_ = path;
}

const std::string ConfigManager::getFastddsProfilePath()
{
    return fastdds_profile_path_;
}

void ConfigManager::clearSetting()
{
    fastdds_profile_path_ = "";
    config_type_ = CONFIG_TYPE_NOT_SET;
}
