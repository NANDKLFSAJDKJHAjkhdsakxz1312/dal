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

#include "hmw_rticonnextdds/converter/InstanceHandleConverter.hpp"

InstanceHandleConverter* InstanceHandleConverter::singleton_ = nullptr;

InstanceHandleConverter::InstanceHandleConverter() {}

InstanceHandleConverter* InstanceHandleConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new InstanceHandleConverter();
    }
    return singleton_;
}

hmw_ret_t
InstanceHandleConverter::ConvertInstanceHandleFromHmwToRtidds(hmw_instance_handle_t* h_ins,
                                                                  DDS_InstanceHandle_t* r_ins)
{
    if (r_ins == nullptr || h_ins == nullptr)
        return HMW_RETCODE_BAD_PARAMETER;
    memcpy(r_ins->keyHash.value, (uint8_t*)&h_ins->segment_0_, 4);
    memcpy(r_ins->keyHash.value + 4, (uint8_t*)&h_ins->segment_1_, 4);
    memcpy(r_ins->keyHash.value + 8, (uint8_t*)&h_ins->segment_2_, 4);
    memcpy(r_ins->keyHash.value + 12, (uint8_t*)&h_ins->segment_3_, 4);
    return HMW_RETCODE_OK;
}

hmw_ret_t
InstanceHandleConverter::ConvertInstanceHandleFromRtiddsToHmw(const DDS_InstanceHandle_t* r_ins,
                                                               hmw_instance_handle_t* h_ins)
{
    if (r_ins == nullptr || h_ins == nullptr)
        return HMW_RETCODE_BAD_PARAMETER;
    memcpy(&h_ins->segment_0_, r_ins->keyHash.value, 4);
    memcpy(&h_ins->segment_1_, r_ins->keyHash.value + 4, 4);
    memcpy(&h_ins->segment_2_, r_ins->keyHash.value + 8, 4);
    memcpy(&h_ins->segment_3_, r_ins->keyHash.value + 12, 4);
    return HMW_RETCODE_OK;
}