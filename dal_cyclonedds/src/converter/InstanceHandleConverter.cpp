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

#include "dal_cyclonedds/converter/InstanceHandleConverter.hpp"

const uint32_t bit_24 = 24;
const uint32_t bit_16 = 16;
const uint32_t bit_8 = 8;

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
InstanceHandleConverter::ConvertInstanceHandleFromDalToCyclonedds(dal_instance_handle_t* d_ins,
                                                               dds_instance_handle_t* c_ins)
{
    if (c_ins == nullptr || d_ins == nullptr)
        return DAL_RETCODE_BAD_PARAMETER;
    *c_ins = d_ins->segment_1_;
    (*c_ins) = (*c_ins) << 32;
    (*c_ins) |= d_ins->segment_0_;
    return DAL_RETCODE_OK;
}

dal_ret_t
InstanceHandleConverter::ConvertInstanceHandleFromCycloneddsToDal(const dds_instance_handle_t* c_ins,
                                                               dal_instance_handle_t* d_ins)
{
    if (c_ins == nullptr || d_ins == nullptr)
        return DAL_RETCODE_BAD_PARAMETER;
    d_ins->segment_0_ = uint32_t(*c_ins);
    d_ins->segment_1_ = uint32_t((*c_ins) >> 32);
    d_ins->segment_2_ = 0u;
    d_ins->segment_3_ = 0u;

    return DAL_RETCODE_OK;
}