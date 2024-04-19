/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "dal_fastdds/converter/SampleInfoConverter.hpp"
#include "dal_fastdds/converter/InstanceHandleConverter.hpp"
#include "dal_fastdds/converter/GuidConverter.hpp"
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

dal_ret_t SampleInfoConverter::ConvertSampleInfoFromFastddsToDal(dal_sample_info_t* d_sampleinfo,
                                                                 SampleInfo* f_sampleinfo)
{
    // sample_state
    switch (f_sampleinfo->sample_state) {
        case eprosima::fastdds::dds::READ_SAMPLE_STATE:
            d_sampleinfo->sample_state = DAL_READ_SAMPLE_STATE;
            break;

        case eprosima::fastdds::dds::NOT_READ_SAMPLE_STATE:
            d_sampleinfo->sample_state = DAL_NOT_READ_SAMPLE_STATE;
            break;
    }

    // view_state;
    switch (f_sampleinfo->view_state) {
        case eprosima::fastdds::dds::NEW_VIEW_STATE:
            d_sampleinfo->view_state = DAL_NEW_VIEW_STATE;
            break;

        case eprosima::fastdds::dds::NOT_NEW_VIEW_STATE:
            d_sampleinfo->view_state = DAL_NOT_NEW_VIEW_STATE;
            break;
    }

    // instance_state;
    switch (f_sampleinfo->instance_state) {
        case eprosima::fastdds::dds::ALIVE_INSTANCE_STATE:
            d_sampleinfo->instance_state = DAL_ALIVE_INSTANCE_STATE;
            break;

        case eprosima::fastdds::dds::NOT_ALIVE_DISPOSED_INSTANCE_STATE:
            d_sampleinfo->instance_state = DAL_NOT_ALIVE_DISPOSED_INSTANCE_STATE;
            break;

        case eprosima::fastdds::dds::NOT_ALIVE_NO_WRITERS_INSTANCE_STATE:
            d_sampleinfo->instance_state = DAL_NOT_ALIVE_NO_WRITERS_INSTANCE_STATE;
            break;
    }

    // source_timestamp;
    d_sampleinfo->source_timestamp.sec = f_sampleinfo->source_timestamp.seconds();
    d_sampleinfo->source_timestamp.nanosec = f_sampleinfo->source_timestamp.nanosec();

    // instance_handle;
    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromFastddsToDal(
        &f_sampleinfo->instance_handle, &d_sampleinfo->instance_handle);
    // publication_handle;
    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromFastddsToDal(
        &f_sampleinfo->publication_handle, &d_sampleinfo->publication_handle);

    d_sampleinfo->disposed_generation_count = (int32_t)f_sampleinfo->disposed_generation_count;
    d_sampleinfo->no_writers_generation_count = (int32_t)f_sampleinfo->no_writers_generation_count;
    d_sampleinfo->sample_rank = (int32_t)f_sampleinfo->sample_rank;
    d_sampleinfo->generation_rank = (int32_t)f_sampleinfo->generation_rank;
    d_sampleinfo->absolute_generation_rank = (int32_t)f_sampleinfo->absolute_generation_rank;
    if (f_sampleinfo->valid_data) {
        d_sampleinfo->valid_data = 1;
    }
    else {
        d_sampleinfo->valid_data = 0;
    }

    GuidConverter::GetInstance()->ConvertGuidFromFastddsToDal(
        &(f_sampleinfo->sample_identity.writer_guid()),
        &(d_sampleinfo->sample_identity.writer_guid));
    d_sampleinfo->sample_identity.sequence_number.high =
        f_sampleinfo->sample_identity.sequence_number().high;
    d_sampleinfo->sample_identity.sequence_number.low =
        f_sampleinfo->sample_identity.sequence_number().low;

    GuidConverter::GetInstance()->ConvertGuidFromFastddsToDal(
        &(f_sampleinfo->related_sample_identity.writer_guid()),
        &(d_sampleinfo->related_sample_identity.writer_guid));
    d_sampleinfo->related_sample_identity.sequence_number.high =
        f_sampleinfo->related_sample_identity.sequence_number().high;
    d_sampleinfo->related_sample_identity.sequence_number.low =
        f_sampleinfo->related_sample_identity.sequence_number().low;

    return DAL_RETCODE_OK;
}
