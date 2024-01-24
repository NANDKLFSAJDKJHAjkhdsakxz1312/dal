/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_cyclonedds/config_manager/ConfigManager.hpp"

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
        LOG_INFO() << "[configloader] no config file take effects." << LOG_ENDL;
        clearSetting();
        return false;
    }

    if (access(pathStr.c_str(), F_OK) != 0) {
        LOG_INFO() << "[configloader - env mode] config file " << pathStr << " not exist."
                   << LOG_ENDL;
        LOG_INFO() << "[configloader] no config file take effects." << LOG_ENDL;
        clearSetting();
        return false;
    }

    if (setenv("CYCLONEDDS_URI", path, 1)) {
        LOG_INFO() << "[configloader - env mode] CYCLONEDDS_URI env set fail." << LOG_ENDL;
        LOG_INFO() << "[configloader] no config file take effects." << LOG_ENDL;
        clearSetting();
        return false;
    }

    setConfigType(CONFIG_TYPE_SET_BY_ENV);
    setCycloneddsProfilePath(pathStr);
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

void ConfigManager::setCycloneddsProfilePath(const std::string path)
{
    cyclonedds_profile_path_ = path;
}

const std::string ConfigManager::getCycloneddsProfilePath()
{
    return cyclonedds_profile_path_;
}

void ConfigManager::clearSetting()
{
    cyclonedds_profile_path_ = "";
    config_type_ = CONFIG_TYPE_NOT_SET;
}
