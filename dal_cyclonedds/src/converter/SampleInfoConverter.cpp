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

#include "dal_cyclonedds/converter/SampleInfoConverter.hpp"
#include "dal_cyclonedds/converter/InstanceHandleConverter.hpp"
#include "dal_cyclonedds/converter/GuidConverter.hpp"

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

dal_ret_t SampleInfoConverter::ConvertSampleInfoFromCycloneddsToDal(dal_sample_info_t* d_sampleinfo,
                                                                    dds_sample_info_t* c_sampleinfo)
{
    // sample_state
    switch (c_sampleinfo->sample_state) {
        case DDS_SST_READ:
            d_sampleinfo->sample_state = DAL_READ_SAMPLE_STATE;
            break;

        case DDS_SST_NOT_READ:
            d_sampleinfo->sample_state = DAL_NOT_READ_SAMPLE_STATE;
            break;
    }

    // view_state;
    switch (c_sampleinfo->view_state) {
        case DDS_VST_NEW:
            d_sampleinfo->view_state = DAL_NEW_VIEW_STATE;
            break;

        case DDS_VST_OLD:
            d_sampleinfo->view_state = DAL_NOT_NEW_VIEW_STATE;
            break;
    }

    // instance_state;
    switch (c_sampleinfo->instance_state) {
        case DDS_IST_ALIVE:
            d_sampleinfo->instance_state = DAL_ALIVE_INSTANCE_STATE;
            break;

        case DDS_IST_NOT_ALIVE_DISPOSED:
            d_sampleinfo->instance_state = DAL_NOT_ALIVE_DISPOSED_INSTANCE_STATE;
            break;

        case DDS_IST_NOT_ALIVE_NO_WRITERS:
            d_sampleinfo->instance_state = DAL_NOT_ALIVE_NO_WRITERS_INSTANCE_STATE;
            break;
    }

    // source_timestamp;
    d_sampleinfo->source_timestamp.sec = c_sampleinfo->source_timestamp / NANSEC_FACTOR;
    d_sampleinfo->source_timestamp.nanosec = c_sampleinfo->source_timestamp % NANSEC_FACTOR;

    // instance_handle;
    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToDal(
        &c_sampleinfo->instance_handle, &d_sampleinfo->instance_handle);
    // publication_handle;
    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToDal(
        &c_sampleinfo->publication_handle, &d_sampleinfo->publication_handle);

    d_sampleinfo->disposed_generation_count = (int32_t)c_sampleinfo->disposed_generation_count;
    d_sampleinfo->no_writers_generation_count = (int32_t)c_sampleinfo->no_writers_generation_count;
    d_sampleinfo->sample_rank = (int32_t)c_sampleinfo->sample_rank;
    d_sampleinfo->generation_rank = (int32_t)c_sampleinfo->generation_rank;
    d_sampleinfo->absolute_generation_rank = (int32_t)c_sampleinfo->absolute_generation_rank;
    if (c_sampleinfo->valid_data) {
        d_sampleinfo->valid_data = 1;
    }
    else {
        d_sampleinfo->valid_data = 0;
    }

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToDal(
        &c_sampleinfo->instance_handle, &d_sampleinfo->instance_handle);

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToDal(
        &c_sampleinfo->publication_handle, &d_sampleinfo->publication_handle);

    return DAL_RETCODE_OK;
}
