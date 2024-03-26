/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_SAMPLE_INFO_CONVERTER_HPP_
#define _DAL_CYCLONEDDS_SAMPLE_INFO_CONVERTER_HPP_

#include "dds/dds.h"
#include "dal/ret_type.h"
#include "dal/sample_info.h"

class SampleInfoConverter
{
protected:
    SampleInfoConverter();
    static SampleInfoConverter* singleton_;

public:
    SampleInfoConverter(SampleInfoConverter& other) = delete;
    void operator=(const SampleInfoConverter&) = delete;
    static SampleInfoConverter* GetInstance();

    dal_ret_t ConvertSampleInfoFromCycloneddsToDal(dal_sample_info_t* d_sampleinfo, dds_sample_info_t* c_sampleinfo);
};

#endif  // _DAL_CYCLONEDDS_SAMPLE_INFO_CONVERTER_HPP_