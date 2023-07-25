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

#include "hmw_cyclonedds/converter/SampleInfoConverter.hpp"
#include "hmw_cyclonedds/converter/InstanceHandleConverter.hpp"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"

#define NANSEC_FACTOR 1000000000

SampleInfoConverter* SampleInfoConverter::singleton_ = nullptr;

SampleInfoConverter::SampleInfoConverter() {}

SampleInfoConverter* SampleInfoConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new SampleInfoConverter();
    }
    return singleton_;
}

hmw_ret_t SampleInfoConverter::ConvertSampleInfoFromCycloneddsToHmw(hmw_sample_info_t* h_sampleinfo,
                                                                    dds_sample_info_t* c_sampleinfo)
{
    // sample_state
    switch (c_sampleinfo->sample_state) {
        case DDS_SST_READ:
            h_sampleinfo->sample_state = HMW_READ_SAMPLE_STATE;
            break;

        case DDS_SST_NOT_READ:
            h_sampleinfo->sample_state = HMW_NOT_READ_SAMPLE_STATE;
            break;
    }

    // view_state;
    switch (c_sampleinfo->view_state) {
        case DDS_VST_NEW:
            h_sampleinfo->view_state = HMW_NEW_VIEW_STATE;
            break;

        case DDS_VST_OLD:
            h_sampleinfo->view_state = HMW_NOT_NEW_VIEW_STATE;
            break;
    }

    // instance_state;
    switch (c_sampleinfo->instance_state) {
        case DDS_IST_ALIVE:
            h_sampleinfo->instance_state = HMW_ALIVE_INSTANCE_STATE;
            break;

        case DDS_IST_NOT_ALIVE_DISPOSED:
            h_sampleinfo->instance_state = HMW_NOT_ALIVE_DISPOSED_INSTANCE_STATE;
            break;

        case DDS_IST_NOT_ALIVE_NO_WRITERS:
            h_sampleinfo->instance_state = HMW_NOT_ALIVE_NO_WRITERS_INSTANCE_STATE;
            break;
    }

    // source_timestamp;
    h_sampleinfo->source_timestamp.sec = c_sampleinfo->source_timestamp / NANSEC_FACTOR;
    h_sampleinfo->source_timestamp.nanosec = c_sampleinfo->source_timestamp % NANSEC_FACTOR;

    // instance_handle;
    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToHmw(
        &c_sampleinfo->instance_handle, &h_sampleinfo->instance_handle);
    // publication_handle;
    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToHmw(
        &c_sampleinfo->publication_handle, &h_sampleinfo->publication_handle);

    h_sampleinfo->disposed_generation_count = (int32_t)c_sampleinfo->disposed_generation_count;
    h_sampleinfo->no_writers_generation_count = (int32_t)c_sampleinfo->no_writers_generation_count;
    h_sampleinfo->sample_rank = (int32_t)c_sampleinfo->sample_rank;
    h_sampleinfo->generation_rank = (int32_t)c_sampleinfo->generation_rank;
    h_sampleinfo->absolute_generation_rank = (int32_t)c_sampleinfo->absolute_generation_rank;
    if (c_sampleinfo->valid_data) {
        h_sampleinfo->valid_data = 1;
    }
    else {
        h_sampleinfo->valid_data = 0;
    }

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToHmw(
        &c_sampleinfo->instance_handle, &h_sampleinfo->instance_handle);

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToHmw(
        &c_sampleinfo->publication_handle, &h_sampleinfo->publication_handle);

    return HMW_RETCODE_OK;
}
