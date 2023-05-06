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

#ifndef _HMW_CYCLONEDDS_SAMPLE_INFO_CONVERTER_HPP_
#define _HMW_CYCLONEDDS_SAMPLE_INFO_CONVERTER_HPP_

#include "cyclonedds/dds/dds.h"
#include "hmw/ret_type.h"
#include "hmw/sample_info.h"

class SampleInfoConverter
{
protected:
    SampleInfoConverter();
    static SampleInfoConverter* singleton_;

public:
    SampleInfoConverter(SampleInfoConverter& other) = delete;
    void operator=(const SampleInfoConverter&) = delete;
    static SampleInfoConverter* GetInstance();

    hmw_ret_t ConvertSampleInfoFromCycloneddsToHmw(hmw_sample_info_t* h_sampleinfo, dds_sample_info_t* c_sampleinfo);
};

#endif  // _HMW_CYCLONEDDS_SAMPLE_INFO_CONVERTER_HPP_