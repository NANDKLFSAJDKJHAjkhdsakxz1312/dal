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
#include "dal_cyclonedds/converter/InstanceHandleConverter.hpp"

TEST(test_convert_instance_handle_from_fastdds_to_dal, instance_handle_convert_default)
{
    dal_instance_handle_t h_ins;
    dds_instance_handle_t c_ins;
    h_ins.segment_0_ = 0x00112233;
    h_ins.segment_1_ = 0x44556677;
    h_ins.segment_2_ = 0;
    h_ins.segment_3_ = 0;
    dal_ret_t ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromDalToCyclonedds(
        &h_ins, &c_ins);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
    
    EXPECT_EQ(c_ins, 0x4455667700112233);
}

TEST(test_convert_instance_handle_from_dal_to_fastdds, instance_handle_convert_default)
{
    dal_instance_handle_t h_ins;
    dds_instance_handle_t c_ins;
    c_ins = 0x4455667700112233;

    dal_ret_t ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToDal(
        &c_ins, &h_ins);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
    EXPECT_EQ(h_ins.segment_0_, 0x00112233);
    EXPECT_EQ(h_ins.segment_1_, 0x44556677);
    EXPECT_EQ(h_ins.segment_2_, 0);
    EXPECT_EQ(h_ins.segment_3_, 0);
}