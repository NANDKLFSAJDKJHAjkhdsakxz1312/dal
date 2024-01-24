/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_cyclonedds/utils/DomainConfigMap.hpp"
#include "dal_cyclonedds/utils/log.hpp"

DomainConfigMap* DomainConfigMap::singleton_ = nullptr;

DomainConfigMap::DomainConfigMap() {}

DomainConfigMap* DomainConfigMap::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new DomainConfigMap();
    }
    return singleton_;
}

void DomainConfigMap::AddDomainConfig(uint32_t domainId, dds_entity_t domainConfig)
{
    std::lock_guard<std::mutex> lkg(mutex_);
    if (map_.find(domainId) == map_.end()) {
        map_[domainId] = std::make_pair(domainConfig, 1);
    } else {
        if (domainConfig != map_[domainId].first) {
            LOG_ERROR_WITH_LOCATION() << "test error log with location" << LOG_ENDL;
            return;
        }
        ++(map_[domainId].second);
    }
}

dds_entity_t DomainConfigMap::GetDomainConfig(uint32_t domainId)
{
    std::lock_guard<std::mutex> lkg(mutex_);
    if (map_.find(domainId) != map_.end()) {
        if (map_[domainId].second > 0) {
            return map_[domainId].first;
        }
    }
    return -1;
}

bool DomainConfigMap::DeleteDomainConfig(uint32_t domainId)
{
    std::lock_guard<std::mutex> lkg(mutex_);
    if (map_.find(domainId) != map_.end()) {
        --(map_[domainId].second);
        if (map_[domainId].second == 0) {
            dds_entity_t config = map_[domainId].first;
            map_.erase(domainId);
            if (dds_delete(config) != DDS_RETCODE_OK) {
                return false;
            }
        }
    }
    return true;
}