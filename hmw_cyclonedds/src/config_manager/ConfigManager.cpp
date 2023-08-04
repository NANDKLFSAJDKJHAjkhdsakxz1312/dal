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

#include "hmw_cyclonedds/config_manager/ConfigManager.hpp"

ConfigManager* ConfigManager::GetInstance()
{
    static ConfigManager instance;
    return &instance;
}

bool ConfigManager::loadConfigProfileByEnv()
{
    const char* path = getenv(HMW_CONFIG_FILE_PATH_ENV);
    if (!path || std::string(path).empty())
        return false;

    std::string pathStr = path;

    if (pathStr.empty()) {
        LOG_INFO() << "[configloader - env mode] env " << HMW_CONFIG_FILE_PATH_ENV << " is empty."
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
