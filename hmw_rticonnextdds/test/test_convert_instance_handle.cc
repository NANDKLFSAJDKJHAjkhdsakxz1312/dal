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
#include "hmw_rticonnextdds/converter/InstanceHandleConverter.hpp"

#define RTI_INSTANCE_HANDLE_LEN 16

static void Debug(uint8_t *buf, int len)
{
    for (int i = 0; i < len; i++) {
        printf("%X", *(buf + i));
    }
    printf("\n");
}

TEST(test_convert_instance_handle_from_rtidds_to_hmw, instance_handle_convert_default)
{
    hmw_instance_handle_t h_ins;
    DDS_InstanceHandle_t r_ins;
    h_ins.segment_0_ = 0x00112233;
    h_ins.segment_1_ = 0x44556677;
    h_ins.segment_2_ = 0;
    h_ins.segment_3_ = 0;
    hmw_ret_t ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromHmwToRtidds(
        &h_ins, &r_ins);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    
    Debug(r_ins.keyHash.value, RTI_INSTANCE_HANDLE_LEN);
    Debug((uint8_t*)&h_ins, RTI_INSTANCE_HANDLE_LEN);
    int dif = memcmp(r_ins.keyHash.value, &h_ins, RTI_INSTANCE_HANDLE_LEN);
    EXPECT_EQ(dif, 0);
}

TEST(test_convert_instance_handle_from_hmw_to_rtidds, instance_handle_convert_default)
{
    hmw_instance_handle_t h_ins;
    DDS_InstanceHandle_t r_ins;

    uint32_t value_1 = 0x00112233;
    uint32_t value_2 = 0x44556677;
    memset(r_ins.keyHash.value, 0, RTI_INSTANCE_HANDLE_LEN);
    memcpy(r_ins.keyHash.value, &value_1, 4);
    memcpy(r_ins.keyHash.value + 4, &value_2, 4);

    hmw_ret_t ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToHmw(
        &r_ins, &h_ins);

    Debug(r_ins.keyHash.value, RTI_INSTANCE_HANDLE_LEN);
    Debug((uint8_t*)&h_ins, RTI_INSTANCE_HANDLE_LEN);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(h_ins.segment_0_, 0x00112233);
    EXPECT_EQ(h_ins.segment_1_, 0x44556677);
    EXPECT_EQ(h_ins.segment_2_, 0);
    EXPECT_EQ(h_ins.segment_3_, 0);
}