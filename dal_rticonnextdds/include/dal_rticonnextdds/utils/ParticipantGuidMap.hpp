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

#ifndef _DAL_RTICONNEXTDDS_PARTICIPANT_GUID_MAP_HPP_
#define _DAL_RTICONNEXTDDS_PARTICIPANT_GUID_MAP_HPP_

#include <string>
#include <iostream>
#include <unordered_map>
#include "dal/guid.h"

struct DalGuidForMap
{
    uint8_t data[GUID_SIZE];

    // DalGuidForMap() = delete;
    DalGuidForMap() {};
    DalGuidForMap(const dal_guid_t& guid)
    {
        // 复制 guidprefix 和 entity_id 到数组中
        memcpy(data, guid.guidprefix.value, GUIDPREFIX_SIZE);
        memcpy(data + GUIDPREFIX_SIZE, guid.entity_id.value, ENTITYID_SIZE);
    }

    DalGuidForMap(const DalGuidForMap& other) {
        memcpy(data, other.data, sizeof(data));
    }

    bool operator==(const DalGuidForMap& other) const
    {
        for (int i = 0; i < GUID_SIZE; ++i) {
            if (data[i] != other.data[i]) {
                return false;
            }
        }
        return true;
    }

    std::size_t operator()(const DalGuidForMap& key) const
    {
        std::size_t hash = 0;
        for (int i = 0; i < sizeof(data); ++i) {
            hash = hash * 31 + data[i];
        }
        return hash;
    }
};

void ParticipantGuidMapInsert(const DalGuidForMap& guid, const std::string& name);
bool ParticipantGuidMapFind(const DalGuidForMap& guid, std::string& name);
void ParticipantGuidMapErase(const DalGuidForMap& guid);

void showGuid(const DalGuidForMap& guid);

#endif  // _DAL_RTICONNEXTDDS_PARTICIPANT_GUID_MAP_HPP_