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

#include "hmw_greenstonedds/converter/SampleInfoConverter.hpp"
#include <dcps/dds_base_type.h>

using namespace DDS;

SampleInfoConverter* SampleInfoConverter::singleton_ = nullptr;

SampleInfoConverter::SampleInfoConverter() {}

SampleInfoConverter* SampleInfoConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new SampleInfoConverter();
    }
    return singleton_;
}

inline uint64_t fraction2nansec(int32_t fraction)
{
    return (uint64_t(fraction) * 1000000000L + 999999999) / (uint64_t(1L) << 32L);
}

hmw_ret_t SampleInfoConverter::ConvertSampleInfoFromGsddsToHmw(hmw_sample_info_t* dest,
                                                               DDS::SSampleInfo* src)
{
    // sample_state
    switch (src->sample_state) {
        case DDS::READ_SAMPLE_STATE:
            dest->sample_state = HMW_READ_SAMPLE_STATE;
            break;
        case DDS::NOT_READ_SAMPLE_STATE:
            dest->sample_state = HMW_NOT_READ_SAMPLE_STATE;
            break;
    }

    // view_state;
    switch (src->view_state) {
        case DDS::NEW_VIEW_STATE:
            dest->view_state = HMW_NEW_VIEW_STATE;
            break;
        case DDS::NOT_NEW_VIEW_STATE:
            dest->view_state = HMW_NOT_NEW_VIEW_STATE;
            break;
    }

    // instance_state;
    switch (src->instance_state) {
        case DDS::ALIVE_INSTANCE_STATE:
            dest->instance_state = HMW_ALIVE_INSTANCE_STATE;
            break;
        case DDS::NOT_ALIVE_DISPOSED_INSTANCE_STATE:
            dest->instance_state = HMW_NOT_ALIVE_DISPOSED_INSTANCE_STATE;
            break;
        case DDS::NOT_ALIVE_NO_WRITERS_INSTANCE_STATE:
            dest->instance_state = HMW_NOT_ALIVE_NO_WRITERS_INSTANCE_STATE;
            break;
    }

    // source_timestamp;
    dest->source_timestamp.sec = src->source_timestamp.seconds;
    dest->source_timestamp.nanosec = fraction2nansec(src->source_timestamp.fraction);

    // instance_handle; TODO:

    // publication_handle; TODO:

    dest->disposed_generation_count = (int32_t)src->disposed_generation_count;
    dest->no_writers_generation_count = (int32_t)src->no_writers_generation_count;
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
