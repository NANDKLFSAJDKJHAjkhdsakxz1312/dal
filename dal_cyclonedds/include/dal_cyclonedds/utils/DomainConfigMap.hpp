/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_DMIAN_CONF_MAP_HPP_
#define _DAL_CYCLONEDDS_DMIAN_CONF_MAP_HPP_

#include <mutex>
#include <string>
#include <unordered_map>
#include "dds/dds.h"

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

#endif  // _DAL_CYCLONEDDS_DMIAN_CONF_MAP_HPP_