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

#include <gtest/gtest.h>
#include "dal_cyclonedds/utils/ParticipantGuidMap.hpp"

TEST(map_test, test_participant_guid_map)
{
    dal_guid_t guid_1;
    memset(&guid_1.entity_id, 0x55, ENTITYID_SIZE);
    memset(&guid_1.guidprefix, 0xEE, GUIDPREFIX_SIZE);

    dal_guid_t guid_2;
    memset(&guid_2.entity_id, 0x22, ENTITYID_SIZE);
    memset(&guid_2.guidprefix, 0xCC, GUIDPREFIX_SIZE);

    DalGuidForMap guid_fro_map_1 = DalGuidForMap(guid_1);
    DalGuidForMap guid_fro_map_2 = DalGuidForMap(guid_2);

    ParticipantGuidMapInsert(guid_fro_map_1, "name_1");
    std::string name_1;
    EXPECT_EQ(ParticipantGuidMapFind(DalGuidForMap(guid_1), name_1), true);
    EXPECT_STREQ(name_1.c_str(), "name_1");

    std::string name_2;
    EXPECT_EQ(ParticipantGuidMapFind(DalGuidForMap(guid_2), name_2), false);

    ParticipantGuidMapErase(DalGuidForMap(guid_1));
    std::string name_1_t;
    EXPECT_EQ(ParticipantGuidMapFind(DalGuidForMap(guid_1), name_1_t), false);
}
