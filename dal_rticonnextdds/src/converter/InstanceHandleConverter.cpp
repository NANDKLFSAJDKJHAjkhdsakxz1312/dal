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

#include "dal_rticonnextdds/converter/InstanceHandleConverter.hpp"

InstanceHandleConverter* InstanceHandleConverter::singleton_ = nullptr;

InstanceHandleConverter::InstanceHandleConverter() {}

InstanceHandleConverter* InstanceHandleConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new InstanceHandleConverter();
    }
    return singleton_;
}

dal_ret_t
InstanceHandleConverter::ConvertInstanceHandleFromDalToRtidds(dal_instance_handle_t* d_ins,
                                                                  DDS_InstanceHandle_t* r_ins)
{
    if (r_ins == nullptr || d_ins == nullptr)
        return DAL_RETCODE_BAD_PARAMETER;
    memcpy(r_ins->keyHash.value, (uint8_t*)&d_ins->segment_0_, 4);
    memcpy(r_ins->keyHash.value + 4, (uint8_t*)&d_ins->segment_1_, 4);
    memcpy(r_ins->keyHash.value + 8, (uint8_t*)&d_ins->segment_2_, 4);
    memcpy(r_ins->keyHash.value + 12, (uint8_t*)&d_ins->segment_3_, 4);
    return DAL_RETCODE_OK;
}

dal_ret_t
InstanceHandleConverter::ConvertInstanceHandleFromRtiddsToDal(const DDS_InstanceHandle_t* r_ins,
                                                               dal_instance_handle_t* d_ins)
{
    if (r_ins == nullptr || d_ins == nullptr)
        return DAL_RETCODE_BAD_PARAMETER;
    memcpy(&d_ins->segment_0_, r_ins->keyHash.value, 4);
    memcpy(&d_ins->segment_1_, r_ins->keyHash.value + 4, 4);
    memcpy(&d_ins->segment_2_, r_ins->keyHash.value + 8, 4);
    memcpy(&d_ins->segment_3_, r_ins->keyHash.value + 12, 4);
    return DAL_RETCODE_OK;
}