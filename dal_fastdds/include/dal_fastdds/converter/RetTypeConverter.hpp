/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_RET_TYPE_CONVERTER_HPP_
#define _DAL_FASTDDS_RET_TYPE_CONVERTER_HPP_

#include "dal/ret_type.h"
#include <fastrtps/types/TypesBase.h>

using namespace eprosima::fastrtps::types;

class RetTypeConverter
{
protected:
    RetTypeConverter();
    static RetTypeConverter* singleton_;

public:
    RetTypeConverter(RetTypeConverter& other) = delete;
    void operator=(const RetTypeConverter&) = delete;
    static RetTypeConverter* GetInstance();

    dal_ret_t ConvertRetFromFastddsToDal(ReturnCode_t f_ret);
};

#endif  // _DAL_FASTDDS_RET_TYPE_CONVERTER_HPP_