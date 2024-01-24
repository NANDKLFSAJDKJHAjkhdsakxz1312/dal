/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <gtest/gtest.h>
#include "dal_cyclonedds/converter/InstanceHandleConverter.hpp"

TEST(test_convert_instance_handle_from_fastdds_to_dal, instance_handle_convert_default)
{
    dal_instance_handle_t d_ins;
    dds_instance_handle_t c_ins;
    d_ins.segment_0_ = 0x00112233;
    d_ins.segment_1_ = 0x44556677;
    d_ins.segment_2_ = 0;
    d_ins.segment_3_ = 0;
    dal_ret_t ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromDalToCyclonedds(
        &d_ins, &c_ins);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
    
    EXPECT_EQ(c_ins, 0x4455667700112233);
}

TEST(test_convert_instance_handle_from_dal_to_fastdds, instance_handle_convert_default)
{
    dal_instance_handle_t d_ins;
    dds_instance_handle_t c_ins;
    c_ins = 0x4455667700112233;

    dal_ret_t ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToDal(
        &c_ins, &d_ins);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
    EXPECT_EQ(d_ins.segment_0_, 0x00112233);
    EXPECT_EQ(d_ins.segment_1_, 0x44556677);
    EXPECT_EQ(d_ins.segment_2_, 0);
    EXPECT_EQ(d_ins.segment_3_, 0);
}