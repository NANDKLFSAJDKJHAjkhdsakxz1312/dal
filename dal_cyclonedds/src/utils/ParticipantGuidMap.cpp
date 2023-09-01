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

#include "dal_cyclonedds/utils/ParticipantGuidMap.hpp"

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
        return true; // 找到了元素
    }
    return false; // 没找到元素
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
