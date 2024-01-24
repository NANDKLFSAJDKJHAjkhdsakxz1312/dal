/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_STATUSMASK_CONVERTER_HPP_
#define _DAL_RTICONNEXTDDS_STATUSMASK_CONVERTER_HPP_

#include "ndds/dds_c/dds_c_infrastructure.h"
#include "dal/ret_type.h"
#include "dal/status.h"

class StatusMaskConverter
{
protected:
    StatusMaskConverter();
    static StatusMaskConverter* singleton_;

public:
    StatusMaskConverter(StatusMaskConverter& other) = delete;
    void operator=(const StatusMaskConverter&) = delete;
    static StatusMaskConverter* GetInstance();

    dal_ret_t ConvertStatusMaskFromDalToRtidds(dal_status_mask_t d_mask, DDS_StatusMask* r_mask);
};

#endif  // _DAL_RTICONNEXTDDS_STATUSMASK_CONVERTER_HPP_