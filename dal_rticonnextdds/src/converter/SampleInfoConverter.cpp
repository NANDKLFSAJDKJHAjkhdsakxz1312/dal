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

#include "dal_rticonnextdds/converter/SampleInfoConverter.hpp"
#include "dal_rticonnextdds/converter/InstanceHandleConverter.hpp"
#include "dal_rticonnextdds/converter/GuidConverter.hpp"

SampleInfoConverter* SampleInfoConverter::singleton_ = nullptr;

SampleInfoConverter::SampleInfoConverter() {}

SampleInfoConverter* SampleInfoConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new SampleInfoConverter();
    }
    return singleton_;
}

dal_ret_t SampleInfoConverter::ConvertSampleInfoFromRtiddsToDal(dal_sample_info_t* h_sampleinfo,
                                                                 DDS_SampleInfo* r_sampleinfo)
{
    switch (r_sampleinfo->sample_state) {
        case DDS_READ_SAMPLE_STATE:
            h_sampleinfo->sample_state = DAL_READ_SAMPLE_STATE;
            break;

        case DDS_NOT_READ_SAMPLE_STATE:
            h_sampleinfo->sample_state = DAL_NOT_READ_SAMPLE_STATE;
            break;
    }

    switch (r_sampleinfo->view_state) {
        case DDS_NEW_VIEW_STATE:
            h_sampleinfo->view_state = DAL_NEW_VIEW_STATE;
            break;

        case DDS_NOT_NEW_VIEW_STATE:
            h_sampleinfo->view_state = DAL_NOT_NEW_VIEW_STATE;
            break;
    }

    switch (r_sampleinfo->instance_state) {
        case DDS_ALIVE_INSTANCE_STATE:
            h_sampleinfo->instance_state = DAL_ALIVE_INSTANCE_STATE;
            break;

        case DDS_NOT_ALIVE_DISPOSED_INSTANCE_STATE:
            h_sampleinfo->instance_state = DAL_NOT_ALIVE_DISPOSED_INSTANCE_STATE;
            break;

        case DDS_NOT_ALIVE_NO_WRITERS_INSTANCE_STATE:
            h_sampleinfo->instance_state = DAL_NOT_ALIVE_NO_WRITERS_INSTANCE_STATE;
            break;
    }

    h_sampleinfo->source_timestamp = {
        r_sampleinfo->source_timestamp.sec, 
        r_sampleinfo->source_timestamp.nanosec
    };

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToDal(
        &r_sampleinfo->instance_handle, &h_sampleinfo->instance_handle);

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToDal(
        &r_sampleinfo->publication_handle, &h_sampleinfo->publication_handle);

    h_sampleinfo->disposed_generation_count = (int32_t)r_sampleinfo->disposed_generation_count;
    h_sampleinfo->no_writers_generation_count = (int32_t)r_sampleinfo->no_writers_generation_count;
    h_sampleinfo->sample_rank = (int32_t)r_sampleinfo->sample_rank;
    h_sampleinfo->generation_rank = (int32_t)r_sampleinfo->generation_rank;
    h_sampleinfo->absolute_generation_rank = (int32_t)r_sampleinfo->absolute_generation_rank;
    if (r_sampleinfo->valid_data) {
        h_sampleinfo->valid_data = 1;
    }
    else {
        h_sampleinfo->valid_data = 0;
    }

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToDal(
        &r_sampleinfo->instance_handle, &h_sampleinfo->instance_handle);

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToDal(
        &r_sampleinfo->publication_handle, &h_sampleinfo->publication_handle);

    return DAL_RETCODE_OK;
}
