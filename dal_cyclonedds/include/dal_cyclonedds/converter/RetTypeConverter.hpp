/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_RET_TYPE_CONVERTER_HPP_
#define _DAL_CYCLONEDDS_RET_TYPE_CONVERTER_HPP_

#include "dds/dds.h"
#include "dds/ddsrt/retcode.h"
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

    dal_ret_t ConvertRetFromCycloneddsToDal(int c_ret);
};

#endif  // _DAL_CYCLONEDDS_RET_TYPE_CONVERTER_HPP_