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
#include "dal_greenstonedds/converter/GuidConverter.hpp"
#include "dal_greenstonedds/entity_impl/DalDomainParticipantImpl.hpp"
#include "dal_greenstonedds/utils/ConfigParse.h"

TEST(test_convert_guid_from_gsdds_to_dal, guid_convert_default)
{
    dal_domain_participant_t* participant =
        dal_create_domain_participant(26, DAL_PARTICIPANT_QOS_DEFAULT, nullptr, DAL_ANY_STATUS);
    EXPECT_NE(participant, nullptr);

    DDS::InstanceHandle_t gHandle =
        reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_)
            ->GsddsDomainParticipant()
            ->get_instance_handle();
    gstone::core::GUID g_guid = GuidConverter::GetInstance()->FetchGuidFromInstanceHandle(gHandle);

    dal_guid_t guid = dal_domain_participant_get_guid(participant);

    auto ret = memcmp(g_guid.guidPrefix.value, guid.guidprefix.value, GUIDPREFIX_SIZE);
    EXPECT_EQ(ret, DAL_RETCODE_OK);

    ret = memcmp(&g_guid.entityId.entityKey[0], &guid.entity_id.value[0], 3);
    EXPECT_EQ(ret, DAL_RETCODE_OK);

    EXPECT_EQ(g_guid.entityId.entityKind, guid.entity_id.value[3]);
    ret = dal_delete_domain_participant(participant);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
}
