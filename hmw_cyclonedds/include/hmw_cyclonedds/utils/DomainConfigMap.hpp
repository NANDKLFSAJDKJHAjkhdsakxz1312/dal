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

#ifndef _HMW_CYCLONEDDS_TOPIC_DESCRIPTOR_MANAGER_HPP_
#define _HMW_CYCLONEDDS_TOPIC_DESCRIPTOR_MANAGER_HPP_

#include <mutex>
#include <string>
#include <unordered_map>
#include "cyclonedds/dds/dds.h"

class DomainConfigMap
{
protected:
    DomainConfigMap();
    static DomainConfigMap* singleton_;

public:
    DomainConfigMap(DomainConfigMap& other) = delete;
    void operator=(const DomainConfigMap&) = delete;
    static DomainConfigMap* GetInstance();

    void AddDomainConfig(uint32_t domainId, dds_entity_t domainConfig);
    bool DeleteDomainConfig(uint32_t domainId);
    dds_entity_t GetDomainConfig(uint32_t domainId);

private:
    std::unordered_map<uint32_t, std::pair<dds_entity_t, uint32_t>> map_;
    std::mutex mutex_;
};

#endif  // _HMW_CYCLONEDDS_TOPIC_DESCRIPTOR_MANAGER_HPP_