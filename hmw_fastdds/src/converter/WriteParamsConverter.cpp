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

void WriteParamsConverter::ConvertWriteParamsFromHmwToFastdds(hmw_write_params_t* hparams,
                                                              WriteParams* fparams)
{
    GuidConverter::GetInstance()->ConvertGuidFromHmwToFastdds(
        &(hparams->sample_identity.writer_guid), &(fparams->sample_identity().writer_guid()));
    fparams->sample_identity().sequence_number().high =
        hparams->sample_identity.sequence_number.high;
    fparams->sample_identity().sequence_number().low = hparams->sample_identity.sequence_number.low;

    GuidConverter::GetInstance()->ConvertGuidFromHmwToFastdds(
        &(hparams->related_sample_identity.writer_guid),
        &(fparams->related_sample_identity().writer_guid()));
    fparams->related_sample_identity().sequence_number().high =
        hparams->related_sample_identity.sequence_number.high;
    fparams->related_sample_identity().sequence_number().low =
        hparams->related_sample_identity.sequence_number.low;
}

void WriteParamsConverter::ConvertWriteParamsFromFastddsToHmw(WriteParams* fparams,
                                                              hmw_write_params_t* hparams)
{
    GuidConverter::GetInstance()->ConvertGuidFromFastddsToHmw(
        &(fparams->sample_identity().writer_guid()), &(hparams->sample_identity.writer_guid));
    hparams->sample_identity.sequence_number.high =
        fparams->sample_identity().sequence_number().high;
    hparams->sample_identity.sequence_number.low = fparams->sample_identity().sequence_number().low;

    GuidConverter::GetInstance()->ConvertGuidFromFastddsToHmw(
        &(fparams->related_sample_identity().writer_guid()),
        &(hparams->related_sample_identity.writer_guid));
    hparams->related_sample_identity.sequence_number.high =
        fparams->related_sample_identity().sequence_number().high;
    hparams->related_sample_identity.sequence_number.low =
        fparams->related_sample_identity().sequence_number().low;
}
