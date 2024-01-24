/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_SAMPLE_INFO_CONVERTER_HPP_
#define _DAL_FASTDDS_SAMPLE_INFO_CONVERTER_HPP_

#include "dal/ret_type.h"
#include "dal/sample_info.h"
#include <fastrtps/types/TypesBase.h>
#include <fastdds/dds/subscriber/SampleInfo.hpp>

using namespace eprosima::fastrtps::types;
using SampleInfo = eprosima::fastdds::dds::SampleInfo;

class SampleInfoConverter
{
protected:
    SampleInfoConverter();
    static SampleInfoConverter* singleton_;

public:
    SampleInfoConverter(SampleInfoConverter& other) = delete;
    void operator=(const SampleInfoConverter&) = delete;
    static SampleInfoConverter* GetInstance();

    dal_ret_t ConvertSampleInfoFromFastddsToDal(dal_sample_info_t* dest, SampleInfo* src);
};

#endif  // _DAL_FASTDDS_SAMPLE_INFO_CONVERTER_HPP_