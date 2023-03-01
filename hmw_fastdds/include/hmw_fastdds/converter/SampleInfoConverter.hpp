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

#ifndef _SAMPLE_INFO_CONVERTER_HPP_
#define _SAMPLE_INFO_CONVERTER_HPP_

#include "hmw/ret_type.h"
#include "hmw/sample_info.h"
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

    hmw_ret_t ConvertSampleInfoFromFastddsToHmw(hmw_sample_info_t* dest,
                                                SampleInfo* src);
};

#endif  // _SAMPLE_INFO_CONVERTER_HPP_