#ifndef _HMW_CYCLONEDDS_CONFIG_MANAGER_HPP_
#define _HMW_CYCLONEDDS_CONFIG_MANAGER_HPP_

#include <cstdlib>
#include <unistd.h>
#include <mutex>
#include <unordered_map>
#include "hmw/config_loader.h"
#include "hmw_cyclonedds/utils/log.hpp"

class ConfigManager {
public:
    enum ConfigType {
        CONFIG_TYPE_NOT_SET = 0,
        CONFIG_TYPE_SET_BY_ENV,
        CONFIG_TYPE_SET_BY_API,
    };

public:
    static ConfigManager* GetInstance();
    void setConfigType(ConfigType type);
    ConfigType getConfigType();
    bool loadConfigProfileByEnv();
    void setCycloneddsProfilePath(const std::string path);
    const std::string getCycloneddsProfilePath();
    void clearSetting();
    
private:
    ConfigManager() = default;
    ~ConfigManager() = default;
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

private:
    ConfigType config_type_ = ConfigType::CONFIG_TYPE_NOT_SET;
    std::string cyclonedds_profile_path_ = "";
};

#endif // _HMW_CYCLONEDDS_CONFIG_MANAGER_HPP_