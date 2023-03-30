/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use,reproduction,or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program,or any portion of
 it,may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#include <gtest/gtest.h>

#include "hmw_greenstonedds/converter/SampleInfoConverter.hpp"

inline uint32_t nansec2fraction(uint64_t nansec)
{
    return nansec * (1L << 32L) / 1000000000L;
}

TEST(test_sample_info_convert, sample_info_convert)
{
    hmw_sample_info_t dest;
    DDS::SampleInfo src;

    // sample_state
    src.sample_state = DDS::SampleStateKind::READ_SAMPLE_STATE;
    ASSERT_EQ(
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(
            &dest, &src),
        HMW_RETCODE_OK);
    EXPECT_EQ(dest.sample_state, HMW_READ_SAMPLE_STATE);

    src.sample_state = DDS::SampleStateKind::NOT_READ_SAMPLE_STATE;
    ASSERT_EQ(
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(
            &dest, &src),
        HMW_RETCODE_OK);
    EXPECT_EQ(dest.sample_state, HMW_NOT_READ_SAMPLE_STATE);

    // view_state;
    src.view_state = DDS::ViewStateKind::NEW_VIEW_STATE;
    ASSERT_EQ(
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(
            &dest, &src),
        HMW_RETCODE_OK);
    EXPECT_EQ(dest.view_state, HMW_NEW_VIEW_STATE);

    src.view_state = DDS::ViewStateKind::NOT_NEW_VIEW_STATE;
    ASSERT_EQ(
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(
            &dest, &src),
        HMW_RETCODE_OK);
    EXPECT_EQ(dest.view_state, HMW_NOT_NEW_VIEW_STATE);

    // instance_state;
    src.instance_state = DDS::InstanceStateKind::ALIVE_INSTANCE_STATE;
    ASSERT_EQ(
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(
            &dest, &src),
        HMW_RETCODE_OK);
    EXPECT_EQ(dest.instance_state, HMW_ALIVE_INSTANCE_STATE);

    src.instance_state =
        DDS::InstanceStateKind::NOT_ALIVE_DISPOSED_INSTANCE_STATE;
    ASSERT_EQ(
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(
            &dest, &src),
        HMW_RETCODE_OK);
    EXPECT_EQ(dest.instance_state, HMW_NOT_ALIVE_DISPOSED_INSTANCE_STATE);

    src.instance_state =
        DDS::InstanceStateKind::NOT_ALIVE_NO_WRITERS_INSTANCE_STATE;
    ASSERT_EQ(
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(
            &dest, &src),
        HMW_RETCODE_OK);
    EXPECT_EQ(dest.instance_state, HMW_NOT_ALIVE_NO_WRITERS_INSTANCE_STATE);

    // source_timestamp;
    src.source_timestamp.seconds = 1;
    src.source_timestamp.fraction = nansec2fraction(100);
    src.disposed_generation_count = 1;
    src.no_writers_generation_count = 1;
    src.sample_rank = 1;
    src.generation_rank = 1;
    src.absolute_generation_rank = 1;

    ASSERT_EQ(
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(
            &dest, &src),
        HMW_RETCODE_OK);

    EXPECT_EQ(dest.source_timestamp.sec, 1);
    EXPECT_EQ(dest.source_timestamp.nanosec, 100);
    EXPECT_EQ(dest.disposed_generation_count, 1);
    EXPECT_EQ(dest.no_writers_generation_count, 1);
    EXPECT_EQ(dest.sample_rank, 1);
    EXPECT_EQ(dest.generation_rank, 1);
    EXPECT_EQ(dest.absolute_generation_rank, 1);

    src.valid_data = true;
    ASSERT_EQ(
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(
            &dest, &src),
        HMW_RETCODE_OK);
    EXPECT_EQ(dest.valid_data, 1);

    src.valid_data = false;
    ASSERT_EQ(
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(
            &dest, &src),
        HMW_RETCODE_OK);
    EXPECT_EQ(dest.valid_data, 0);

    // instance_handle; TODO:

    // publication_handle; TODO:
}