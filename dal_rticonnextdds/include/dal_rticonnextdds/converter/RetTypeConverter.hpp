/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_RET_TYPE_CONVERTER_HPP_
#define _DAL_RTICONNEXTDDS_RET_TYPE_CONVERTER_HPP_

#include "ndds/dds_c/dds_c_infrastructure.h"
#include "dal/ret_type.h"

class RetTypeConverter
{
protected:
    RetTypeConverter();
    static RetTypeConverter* singleton_;

public:
    RetTypeConverter(RetTypeConverter& other) = delete;
    void operator=(const RetTypeConverter&) = delete;
    static RetTypeConverter* GetInstance();

    dal_ret_t ConvertRetFromRtiddsToDal(DDS_ReturnCode_t r_ret);
};

#endif  // _DAL_RTICONNEXTDDS_RET_TYPE_CONVERTER_HPP_