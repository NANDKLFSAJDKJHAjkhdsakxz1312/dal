/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include "hmw_fastdds/converter/InstanceHandleConverter.hpp"

InstanceHandleConverter * InstanceHandleConverter::singleton_ = nullptr;

InstanceHandleConverter::InstanceHandleConverter() {}

InstanceHandleConverter * InstanceHandleConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new InstanceHandleConverter();
    }
    return singleton_;
}

hmw_ret_t
InstanceHandleConverter::ConvertInstanceHandleFromHmwToFastdds(
    hmw_instance_handle_t * h_ins, InstanceHandle_t * f_ins)
{
    if (f_ins == nullptr || h_ins == nullptr)
        return HMW_RETCODE_BAD_PARAMETER;
    (f_ins->value)[0] = (reinterpret_cast<uint8_t *>(&h_ins->segment_0_))[0];
    (f_ins->value)[1] = (reinterpret_cast<uint8_t *>(&h_ins->segment_0_))[1];
    (f_ins->value)[2] = (reinterpret_cast<uint8_t *>(&h_ins->segment_0_))[2];
    (f_ins->value)[3] = (reinterpret_cast<uint8_t *>(&h_ins->segment_0_))[3];
    (f_ins->value)[4] = (reinterpret_cast<uint8_t *>(&h_ins->segment_1_))[0];
    (f_ins->value)[5] = (reinterpret_cast<uint8_t *>(&h_ins->segment_1_))[1];
    (f_ins->value)[6] = (reinterpret_cast<uint8_t *>(&h_ins->segment_1_))[2];
    (f_ins->value)[7] = (reinterpret_cast<uint8_t *>(&h_ins->segment_1_))[3];

    (f_ins->value)[8] = (reinterpret_cast<uint8_t *>(&h_ins->segment_2_))[0];
    (f_ins->value)[9] = (reinterpret_cast<uint8_t *>(&h_ins->segment_2_))[1];
    (f_ins->value)[10] = (reinterpret_cast<uint8_t *>(&h_ins->segment_2_))[2];
    (f_ins->value)[11] = (reinterpret_cast<uint8_t *>(&h_ins->segment_2_))[3];
    (f_ins->value)[12] = (reinterpret_cast<uint8_t *>(&h_ins->segment_3_))[0];
    (f_ins->value)[13] = (reinterpret_cast<uint8_t *>(&h_ins->segment_3_))[1];
    (f_ins->value)[14] = (reinterpret_cast<uint8_t *>(&h_ins->segment_3_))[2];
    (f_ins->value)[15] = (reinterpret_cast<uint8_t *>(&h_ins->segment_3_))[3];
    return HMW_RETCODE_OK;
}

hmw_ret_t
InstanceHandleConverter::ConvertInstanceHandleFromFastddsToHmw(
    InstanceHandle_t * f_ins, hmw_instance_handle_t * h_ins)
{
    if (f_ins == nullptr || h_ins == nullptr)
        return HMW_RETCODE_BAD_PARAMETER;
    (reinterpret_cast<uint8_t *>(&h_ins->segment_0_))[0] = (f_ins->value)[0];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_0_))[1] = (f_ins->value)[1];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_0_))[2] = (f_ins->value)[2];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_0_))[3] = (f_ins->value)[3];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_1_))[0] = (f_ins->value)[4];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_1_))[1] = (f_ins->value)[5];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_1_))[2] = (f_ins->value)[6];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_1_))[3] = (f_ins->value)[7];

    (reinterpret_cast<uint8_t *>(&h_ins->segment_2_))[0] = (f_ins->value)[8];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_2_))[1] = (f_ins->value)[9];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_2_))[2] = (f_ins->value)[10];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_2_))[3] = (f_ins->value)[11];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_3_))[0] = (f_ins->value)[12];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_3_))[1] = (f_ins->value)[13];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_3_))[2] = (f_ins->value)[14];
    (reinterpret_cast<uint8_t *>(&h_ins->segment_3_))[3] = (f_ins->value)[15];
    return HMW_RETCODE_OK;
}