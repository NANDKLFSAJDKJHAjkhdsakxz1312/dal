/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#include "hmw_fastdds/converter/SampleInfoConverter.hpp"
#include "hmw_fastdds/converter/InstanceHandleConverter.hpp"
#include "hmw_fastdds/converter/GuidConverter.hpp"
#include <fastdds/dds/subscriber/SampleState.hpp>

using namespace eprosima::fastrtps::types;

SampleInfoConverter* SampleInfoConverter::singleton_ = nullptr;

SampleInfoConverter::SampleInfoConverter() {}

SampleInfoConverter* SampleInfoConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new SampleInfoConverter();
    }
    return singleton_;
}

hmw_ret_t SampleInfoConverter::ConvertSampleInfoFromFastddsToHmw(
    hmw_sample_info_t* h_sampleinfo, SampleInfo* f_sampleinfo)
{
    // sample_state
    switch (f_sampleinfo->sample_state) {
        case eprosima::fastdds::dds::READ_SAMPLE_STATE:
            h_sampleinfo->sample_state = HMW_READ_SAMPLE_STATE;
            break;

        case eprosima::fastdds::dds::NOT_READ_SAMPLE_STATE:
            h_sampleinfo->sample_state = HMW_NOT_READ_SAMPLE_STATE;
            break;
    }

    // view_state;
    switch (f_sampleinfo->view_state) {
        case eprosima::fastdds::dds::NEW_VIEW_STATE:
            h_sampleinfo->view_state = HMW_NEW_VIEW_STATE;
            break;

        case eprosima::fastdds::dds::NOT_NEW_VIEW_STATE:
            h_sampleinfo->view_state = HMW_NOT_NEW_VIEW_STATE;
            break;
    }

    // instance_state;
    switch (f_sampleinfo->instance_state) {
        case eprosima::fastdds::dds::ALIVE_INSTANCE_STATE:
            h_sampleinfo->instance_state = HMW_ALIVE_INSTANCE_STATE;
            break;

        case eprosima::fastdds::dds::NOT_ALIVE_DISPOSED_INSTANCE_STATE:
            h_sampleinfo->instance_state =
                HMW_NOT_ALIVE_DISPOSED_INSTANCE_STATE;
            break;

        case eprosima::fastdds::dds::NOT_ALIVE_NO_WRITERS_INSTANCE_STATE:
            h_sampleinfo->instance_state =
                HMW_NOT_ALIVE_NO_WRITERS_INSTANCE_STATE;
            break;
    }

    // source_timestamp;
    h_sampleinfo->source_timestamp.sec =
        f_sampleinfo->source_timestamp.seconds();
    h_sampleinfo->source_timestamp.nanosec =
        f_sampleinfo->source_timestamp.nanosec();

    // instance_handle;
    InstanceHandleConverter::GetInstance()
        ->ConvertInstanceHandleFromFastddsToHmw(&f_sampleinfo->instance_handle,
                                                &h_sampleinfo->instance_handle);
    // publication_handle;
    InstanceHandleConverter::GetInstance()
        ->ConvertInstanceHandleFromFastddsToHmw(
            &f_sampleinfo->publication_handle,
            &h_sampleinfo->publication_handle);

    h_sampleinfo->disposed_generation_count =
        (int32_t)f_sampleinfo->disposed_generation_count;
    h_sampleinfo->no_writers_generation_count =
        (int32_t)f_sampleinfo->no_writers_generation_count;
    h_sampleinfo->sample_rank = (int32_t)f_sampleinfo->sample_rank;
    h_sampleinfo->generation_rank = (int32_t)f_sampleinfo->generation_rank;
    h_sampleinfo->absolute_generation_rank =
        (int32_t)f_sampleinfo->absolute_generation_rank;
    if (f_sampleinfo->valid_data) {
        h_sampleinfo->valid_data = 1;
    }
    else {
        h_sampleinfo->valid_data = 0;
    }

    GuidConverter::GetInstance()->ConvertGuidFromFastddsToHmw(
        &(f_sampleinfo->sample_identity.writer_guid()),
        &(h_sampleinfo->sample_identity.writer_guid));
    h_sampleinfo->sample_identity.sequence_number.high =
        f_sampleinfo->sample_identity.sequence_number().high;
    h_sampleinfo->sample_identity.sequence_number.low =
        f_sampleinfo->sample_identity.sequence_number().low;

    GuidConverter::GetInstance()->ConvertGuidFromFastddsToHmw(
        &(f_sampleinfo->related_sample_identity.writer_guid()),
        &(h_sampleinfo->related_sample_identity.writer_guid));
    h_sampleinfo->related_sample_identity.sequence_number.high =
        f_sampleinfo->related_sample_identity.sequence_number().high;
    h_sampleinfo->related_sample_identity.sequence_number.low =
        f_sampleinfo->related_sample_identity.sequence_number().low;

    return HMW_RETCODE_OK;
}
