/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_SAMPLE_INFO_CONVERTER_HPP_
#define _DAL_RTICONNEXTDDS_SAMPLE_INFO_CONVERTER_HPP_

#include "ndds/dds_c/dds_c_subscription.h"
#include "dal/ret_type.h"
#include "dal/sample_info.h"

typedef struct DDS_SampleInfo DDS_SampleInfo;

class SampleInfoConverter
{
protected:
    SampleInfoConverter();
    static SampleInfoConverter* singleton_;

public:
    SampleInfoConverter(SampleInfoConverter& other) = delete;
    void operator=(const SampleInfoConverter&) = delete;
    static SampleInfoConverter* GetInstance();

    dal_ret_t ConvertSampleInfoFromRtiddsToDal(dal_sample_info_t* d_sampleinfo, DDS_SampleInfo* r_sampleinfo);
};

#endif  // _DAL_RTICONNEXTDDS_SAMPLE_INFO_CONVERTER_HPP_