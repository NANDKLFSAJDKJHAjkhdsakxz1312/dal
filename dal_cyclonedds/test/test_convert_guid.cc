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
#include "dal/domain_participant.h"
#include "dal_cyclonedds/entity_impl/DalDomainParticipantImpl.hpp"
#include "dal_cyclonedds/converter/GuidConverter.hpp"
#include <dds/dds.h>

TEST(GuidConverter, ConvertGuidFromCycloneddsToDal)
{
    dal_domain_participant_t* participant = nullptr;
    participant = dal_create_domain_participant(20, DAL_PARTICIPANT_QOS_DEFAULT, nullptr, DAL_ANY_STATUS);
    EXPECT_NE(participant, nullptr);
    
    dds_entity_t c_participant;
    c_participant = (reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_))->CycloneddsDomainParticipant();
    EXPECT_GT(c_participant, 0);
    
    dds_guid_t c_guid;
    EXPECT_EQ(dds_get_guid(c_participant, &c_guid), DDS_RETCODE_OK);
    
    ddsi_guid_t c_guid_s;
    memcpy(&c_guid_s, &c_guid, sizeof(ddsi_guid_t));
    
    dal_guid_t d_guid = dal_domain_participant_get_guid(participant);
    
    auto ret = memcmp(c_guid_s.prefix.s, d_guid.guidprefix.value, GUIDPREFIX_SIZE);
    EXPECT_EQ(0, ret);

    uint8_t c_entityid_value[ENTITYID_SIZE];
    memcpy(c_entityid_value, (uint8_t*)&c_guid_s.entityid.u, ENTITYID_SIZE);
    ret = memcmp(c_entityid_value, d_guid.entity_id.value, ENTITYID_SIZE);
    EXPECT_EQ(0, ret);
}
