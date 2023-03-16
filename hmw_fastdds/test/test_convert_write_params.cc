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
#include "hmw_fastdds/converter/WriteParamsConverter.hpp"

#include <fastdds/dds/domain/DomainParticipantFactory.hpp>

using namespace eprosima::fastrtps::rtps;


TEST(test_convert_guid_from_fastdds_to_hmw, convert_write_params)
{
    uint8_t uchs[16] = {0x00,
                        0x11,
                        0x22,
                        0x33,
                        0x44,
                        0x55,
                        0x66,
                        0x77,
                        0x88,
                        0x99,
                        0xaa,
                        0xbb,
                        0xcc,
                        0xdd,
                        0xee,
                        0xff};

    GUID_t f_guid;
    memcpy(f_guid.guidPrefix.value, uchs, 12);
    memcpy(f_guid.entityId.value, uchs + 12, 4);

    WriteParams f_params;
    hmw_write_params_t h_params = {0};
    f_params.sample_identity().writer_guid(f_guid);
    f_params.sample_identity().sequence_number().high = 111222;
    f_params.sample_identity().sequence_number().low = 333444;

    f_params.related_sample_identity().writer_guid(f_guid);
    f_params.related_sample_identity().sequence_number().high = 111222;
    f_params.related_sample_identity().sequence_number().low = 333444;

    WriteParamsConverter::GetInstance()->ConvertWriteParamsFromFastddsToHmw(
        &f_params, &h_params);

    EXPECT_EQ(0,
              memcmp(h_params.sample_identity.writer_guid.guidprefix.value,
                     uchs,
                     GUIDPREFIX_SIZE));
    EXPECT_EQ(0,
              memcmp(h_params.sample_identity.writer_guid.entity_id.value,
                     uchs + GUIDPREFIX_SIZE,
                     ENTITYID_SIZE));
    EXPECT_EQ(h_params.sample_identity.sequence_number.high, 111222);
    EXPECT_EQ(h_params.sample_identity.sequence_number.low, 333444);
}

TEST(test_convert_guid_from_hmw_to_fastdds, convert_write_params)
{
    uint8_t uchs[16] = {0x00,
                        0x11,
                        0x22,
                        0x33,
                        0x44,
                        0x55,
                        0x66,
                        0x77,
                        0x88,
                        0x99,
                        0xaa,
                        0xbb,
                        0xcc,
                        0xdd,
                        0xee,
                        0xff};
    hmw_write_params_t h_params = {0};
    WriteParams f_params;
    memcpy(h_params.sample_identity.writer_guid.guidprefix.value,
           uchs,
           GUIDPREFIX_SIZE);
    memcpy(h_params.sample_identity.writer_guid.entity_id.value,
           uchs + GUIDPREFIX_SIZE,
           ENTITYID_SIZE);
    h_params.sample_identity.sequence_number.high = 112233;
    h_params.sample_identity.sequence_number.low = 445566;

    WriteParamsConverter::GetInstance()->ConvertWriteParamsFromHmwToFastdds(
        &h_params, &f_params);

    EXPECT_EQ(0,
              memcmp(f_params.sample_identity().writer_guid().guidPrefix.value,
                     uchs,
                     GUIDPREFIX_SIZE));
    EXPECT_EQ(0,
              memcmp(f_params.sample_identity().writer_guid().entityId.value,
                     uchs + GUIDPREFIX_SIZE,
                     ENTITYID_SIZE));
    EXPECT_EQ(f_params.sample_identity().sequence_number().high, 112233);
    EXPECT_EQ(f_params.sample_identity().sequence_number().low, 445566);
}
