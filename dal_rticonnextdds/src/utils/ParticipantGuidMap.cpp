/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_rticonnextdds/utils/ParticipantGuidMap.hpp"

static std::unordered_map<DalGuidForMap, std::string, DalGuidForMap> ParticipantGuidMap;

void ParticipantGuidMapInsert(const DalGuidForMap& guid, const std::string& name)
{
    ParticipantGuidMap[guid] = name;
}

bool ParticipantGuidMapFind(const DalGuidForMap& guid, std::string& name)
{
    auto it = ParticipantGuidMap.find(guid);
    if (it != ParticipantGuidMap.end()) {
        name = it->second;
        return true;
    }
    return false;
}

void ParticipantGuidMapErase(const DalGuidForMap& guid)
{
    ParticipantGuidMap.erase(guid);
}

void showGuid(const DalGuidForMap& guid) {
    for (int i = 0; i < 16; i++) {
        std::cout << (uint32_t)(guid.data[i]) << " ";
    }
    std::cout << std::endl;
}
