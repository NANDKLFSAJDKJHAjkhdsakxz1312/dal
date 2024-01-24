/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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
