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

#include "hmw_fastdds/converter/InstanceHandleConverter.hpp"

TEST(test_convert_instance_handle_from_fastdds_to_hmw,
     instance_handle_convert_default)
{
    hmw_instance_handle_t h_ins;
    InstanceHandle_t f_ins;
    h_ins.segment_0_ = 0x00112233;
    h_ins.segment_1_ = 0x44556677;
    h_ins.segment_2_ = 0x8899AABB;
    h_ins.segment_3_ = 0xCCDDEEFF;
    hmw_ret_t ret = InstanceHandleConverter::GetInstance()
                        ->ConvertInstanceHandleFromHmwToFastdds(&h_ins, &f_ins);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(f_ins.value[0], 0x33);
    EXPECT_EQ(f_ins.value[1], 0x22);
    EXPECT_EQ(f_ins.value[2], 0x11);
    EXPECT_EQ(f_ins.value[3], 0x00);
    EXPECT_EQ(f_ins.value[4], 0x77);
    EXPECT_EQ(f_ins.value[5], 0x66);
    EXPECT_EQ(f_ins.value[6], 0x55);
    EXPECT_EQ(f_ins.value[7], 0x44);
    EXPECT_EQ(f_ins.value[8], 0xBB);
    EXPECT_EQ(f_ins.value[9], 0xAA);
    EXPECT_EQ(f_ins.value[10], 0x99);
    EXPECT_EQ(f_ins.value[11], 0x88);
    EXPECT_EQ(f_ins.value[12], 0xFF);
    EXPECT_EQ(f_ins.value[13], 0xEE);
    EXPECT_EQ(f_ins.value[14], 0xDD);
    EXPECT_EQ(f_ins.value[15], 0xCC);
}

TEST(test_convert_instance_handle_from_hmw_to_fastdds,
     instance_handle_convert_default)
{
    hmw_instance_handle_t h_ins;
    InstanceHandle_t f_ins;
    f_ins.value[0] = 0x33;
    f_ins.value[1] = 0x22;
    f_ins.value[2] = 0x11;
    f_ins.value[3] = 0x00;
    f_ins.value[4] = 0x77;
    f_ins.value[5] = 0x66;
    f_ins.value[6] = 0x55;
    f_ins.value[7] = 0x44;
    f_ins.value[8] = 0xBB;
    f_ins.value[9] = 0xAA;
    f_ins.value[10] = 0x99;
    f_ins.value[11] = 0x88;
    f_ins.value[12] = 0xFF;
    f_ins.value[13] = 0xEE;
    f_ins.value[14] = 0xDD;
    f_ins.value[15] = 0xCC;
    hmw_ret_t ret = InstanceHandleConverter::GetInstance()
                        ->ConvertInstanceHandleFromFastddsToHmw(&f_ins, &h_ins);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(h_ins.segment_0_, 0x00112233);
    EXPECT_EQ(h_ins.segment_1_, 0x44556677);
    EXPECT_EQ(h_ins.segment_2_, 0x8899AABB);
    EXPECT_EQ(h_ins.segment_3_, 0xCCDDEEFF);
}