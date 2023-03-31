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

#include "hmw_fastdds/converter/WriteParamsConverter.hpp"
#include "hmw_fastdds/converter/GuidConverter.hpp"

WriteParamsConverter* WriteParamsConverter::singleton_ = nullptr;

WriteParamsConverter::WriteParamsConverter() {}

WriteParamsConverter* WriteParamsConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new WriteParamsConverter();
    }
    return singleton_;
}

void WriteParamsConverter::ConvertWriteParamsFromHmwToFastdds(hmw_write_params_t* h_params,
                                                              WriteParams* f_params)
{
    GuidConverter::GetInstance()->ConvertGuidFromHmwToFastdds(
        &(h_params->sample_identity.writer_guid), &(f_params->sample_identity().writer_guid()));
    f_params->sample_identity().sequence_number().high =
        h_params->sample_identity.sequence_number.high;
    f_params->sample_identity().sequence_number().low =
        h_params->sample_identity.sequence_number.low;

    GuidConverter::GetInstance()->ConvertGuidFromHmwToFastdds(
        &(h_params->related_sample_identity.writer_guid),
        &(f_params->related_sample_identity().writer_guid()));
    f_params->related_sample_identity().sequence_number().high =
        h_params->related_sample_identity.sequence_number.high;
    f_params->related_sample_identity().sequence_number().low =
        h_params->related_sample_identity.sequence_number.low;
}

void WriteParamsConverter::ConvertWriteParamsFromFastddsToHmw(WriteParams* f_params,
                                                              hmw_write_params_t* h_params)
{
    GuidConverter::GetInstance()->ConvertGuidFromFastddsToHmw(
        &(f_params->sample_identity().writer_guid()), &(h_params->sample_identity.writer_guid));
    h_params->sample_identity.sequence_number.high =
        f_params->sample_identity().sequence_number().high;
    h_params->sample_identity.sequence_number.low =
        f_params->sample_identity().sequence_number().low;

    GuidConverter::GetInstance()->ConvertGuidFromFastddsToHmw(
        &(f_params->related_sample_identity().writer_guid()),
        &(h_params->related_sample_identity.writer_guid));
    h_params->related_sample_identity.sequence_number.high =
        f_params->related_sample_identity().sequence_number().high;
    h_params->related_sample_identity.sequence_number.low =
        f_params->related_sample_identity().sequence_number().low;
}
