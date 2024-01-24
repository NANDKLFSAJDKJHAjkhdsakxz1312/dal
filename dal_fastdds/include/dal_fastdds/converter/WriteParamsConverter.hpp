/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_WRITE_PARAMS_CONVERT_HPP_
#define _DAL_FASTDDS_WRITE_PARAMS_CONVERT_HPP_

#include "dal/base_type.h"
#include "dal/write_params.h"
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

    void ConvertWriteParamsFromDalToFastdds(dal_write_params_t* hparams, WriteParams* fparams);
    void ConvertWriteParamsFromFastddsToDal(WriteParams* fparams, dal_write_params_t* hparams);
};

#endif  // _DAL_FASTDDS_WRITE_PARAMS_CONVERT_HPP_