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

#include "hmw_cyclonedds/utils/DomainConfigMap.hpp"
#include "hmw_cyclonedds/utils/log.hpp"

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