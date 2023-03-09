/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#include <gtest/gtest.h>

#include "hmw/domain_participant.h"
#include "hmw_fastdds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_fastdds/converter/GuidConverter.hpp"

#include <fastdds/dds/domain/DomainParticipantFactory.hpp>

TEST(test_convert_guid_from_fastdds_to_hmw, guid_convert_default)
{
    hmw_domain_participant_t* participant = hmw_create_domain_participant(
        20, HMW_PARTICIPANT_QOS_DEFAULT, nullptr, HMW_ANY_STATUS);
    auto f_participant =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
            ->fastddsDomainParticipant();
    auto f_guid = f_participant->guid();
    hmw_guid_t guid = hmw_domain_participant_get_guid(participant);

    auto ret =
        memcmp(f_guid.guidPrefix.value, guid.guidprefix.value, GUIDPREFIX_SIZE);
    EXPECT_EQ(0,ret);

    ret = memcmp(f_guid.entityId.value, guid.entity_id.value, ENTITYID_SIZE);
    EXPECT_EQ(0, ret);
}
