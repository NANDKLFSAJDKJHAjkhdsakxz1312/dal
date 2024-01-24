/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_STATUSMASK_CONVERTER_HPP_
#define _DAL_FASTDDS_STATUSMASK_CONVERTER_HPP_

#include "dal/ret_type.h"
#include "dal/status.h"

#include <fastdds/dds/core/status/StatusMask.hpp>

using namespace eprosima::fastdds::dds;

class StatusMaskConverter
{
protected:
    StatusMaskConverter();
    static StatusMaskConverter* singleton_;

public:
    StatusMaskConverter(StatusMaskConverter& other) = delete;
    void operator=(const StatusMaskConverter&) = delete;
    static StatusMaskConverter* GetInstance();

    dal_ret_t ConvertStatusMaskFromDalToFastdds(dal_status_mask_t hmask, StatusMask* fmask);
};

#endif  // _DAL_FASTDDS_STATUSMASK_CONVERTER_HPP_