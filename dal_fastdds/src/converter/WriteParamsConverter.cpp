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

#include "dal_fastdds/converter/WriteParamsConverter.hpp"
#include "dal_fastdds/converter/GuidConverter.hpp"

WriteParamsConverter* WriteParamsConverter::singleton_ = nullptr;

WriteParamsConverter::WriteParamsConverter() {}

WriteParamsConverter* WriteParamsConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new WriteParamsConverter();
    }
    return singleton_;
}

void WriteParamsConverter::ConvertWriteParamsFromDalToFastdds(dal_write_params_t* d_params,
                                                              WriteParams* f_params)
{
    GuidConverter::GetInstance()->ConvertGuidFromDalToFastdds(
        &(d_params->sample_identity.writer_guid), &(f_params->sample_identity().writer_guid()));
    f_params->sample_identity().sequence_number().high =
        d_params->sample_identity.sequence_number.high;
    f_params->sample_identity().sequence_number().low =
        d_params->sample_identity.sequence_number.low;

    GuidConverter::GetInstance()->ConvertGuidFromDalToFastdds(
        &(d_params->related_sample_identity.writer_guid),
        &(f_params->related_sample_identity().writer_guid()));
    f_params->related_sample_identity().sequence_number().high =
        d_params->related_sample_identity.sequence_number.high;
    f_params->related_sample_identity().sequence_number().low =
        d_params->related_sample_identity.sequence_number.low;
}

void WriteParamsConverter::ConvertWriteParamsFromFastddsToDal(WriteParams* f_params,
                                                              dal_write_params_t* d_params)
{
    GuidConverter::GetInstance()->ConvertGuidFromFastddsToDal(
        &(f_params->sample_identity().writer_guid()), &(d_params->sample_identity.writer_guid));
    d_params->sample_identity.sequence_number.high =
        f_params->sample_identity().sequence_number().high;
    d_params->sample_identity.sequence_number.low =
        f_params->sample_identity().sequence_number().low;

    GuidConverter::GetInstance()->ConvertGuidFromFastddsToDal(
        &(f_params->related_sample_identity().writer_guid()),
        &(d_params->related_sample_identity.writer_guid));
    d_params->related_sample_identity.sequence_number.high =
        f_params->related_sample_identity().sequence_number().high;
    d_params->related_sample_identity.sequence_number.low =
        f_params->related_sample_identity().sequence_number().low;
}
