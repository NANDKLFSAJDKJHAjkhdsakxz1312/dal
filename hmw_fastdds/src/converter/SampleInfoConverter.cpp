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

hmw_ret_t
SampleInfoConverter::ConvertSampleInfoFromFastddsToHmw(hmw_sample_info_t* dest,
                                                       SampleInfo* src)
{
    // sample_state
    switch (src->sample_state) {
        case eprosima::fastdds::dds::READ_SAMPLE_STATE:
            dest->sample_state = HMW_READ_SAMPLE_STATE;
            break;

        case eprosima::fastdds::dds::NOT_READ_SAMPLE_STATE:
            dest->sample_state = HMW_NOT_READ_SAMPLE_STATE;
            break;
    }

    // view_state;
    switch (src->view_state) {
        case eprosima::fastdds::dds::NEW_VIEW_STATE:
            dest->view_state = HMW_NEW_VIEW_STATE;
            break;

        case eprosima::fastdds::dds::NOT_NEW_VIEW_STATE:
            dest->view_state = HMW_NOT_NEW_VIEW_STATE;
            break;
    }

    // instance_state;
    switch (src->instance_state) {
        case eprosima::fastdds::dds::ALIVE_INSTANCE_STATE:
            dest->instance_state = HMW_ALIVE_INSTANCE_STATE;
            break;

        case eprosima::fastdds::dds::NOT_ALIVE_DISPOSED_INSTANCE_STATE:
            dest->instance_state = HMW_NOT_ALIVE_DISPOSED_INSTANCE_STATE;
            break;

        case eprosima::fastdds::dds::NOT_ALIVE_NO_WRITERS_INSTANCE_STATE:
            dest->instance_state = HMW_NOT_ALIVE_NO_WRITERS_INSTANCE_STATE;
            break;
    }

    // source_timestamp;
    dest->source_timestamp.sec = src->source_timestamp.seconds();
    dest->source_timestamp.nanosec = src->source_timestamp.nanosec();

    // instance_handle;
    InstanceHandleConverter::GetInstance()
        ->ConvertInstanceHandleFromFastddsToHmw(&src->instance_handle,
                                                &dest->instance_handle);
    // publication_handle;
    InstanceHandleConverter::GetInstance()
        ->ConvertInstanceHandleFromFastddsToHmw(&src->publication_handle,
                                                &dest->publication_handle);

    dest->disposed_generation_count = (int32_t)src->disposed_generation_count;
    dest->no_writers_generation_count =
        (int32_t)src->no_writers_generation_count;
    dest->sample_rank = (int32_t)src->sample_rank;
    dest->generation_rank = (int32_t)src->generation_rank;
    dest->absolute_generation_rank = (int32_t)src->absolute_generation_rank;
    if (src->valid_data) {
        dest->valid_data = 1;
    }
    else {
        dest->valid_data = 0;
    }

    return HMW_RETCODE_OK;
}
