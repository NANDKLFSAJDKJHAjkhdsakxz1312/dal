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

#ifndef _WRITE_PARAMS_CONVERT_HPP_
#define _WRITE_PARAMS_CONVERT_HPP_

#include "hmw/base_type.h"
#include "hmw/write_params.h"

#include <fastrtps/rtps/common/WriteParams.h>

using namespace eprosima::fastrtps::rtps;

class WriteParamsConverter
{
protected:
    WriteParamsConverter();
    static WriteParamsConverter* singleton_;

public:
    WriteParamsConverter(WriteParamsConverter& other) = delete;
    void operator=(const WriteParamsConverter&) = delete;
    static WriteParamsConverter* GetInstance();

    void ConvertWriteParamsFromHmwToFastdds(hmw_write_params_t* hparams,
                                           WriteParams* fparams);
    void ConvertWriteParamsFromFastddsToHmw(WriteParams* fparams,
                                           hmw_write_params_t* hparams);
};

#endif  // _WRITE_PARAMS_CONVERT_HPP_