/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_DATA_CONVERTER_HPP_
#define _DAL_RTICONNEXTDDS_DATA_CONVERTER_HPP_

#include "ndds/ndds_c.h"
#include "ndds/dds_c/dds_c_common.h"
#include "ndds/dds_c/dds_c_infrastructure.h"
#include "dal/locator.h"

class LocatorKindConverter
{
protected:
    LocatorKindConverter();
    static LocatorKindConverter* singleton_;

public:
    LocatorKindConverter(LocatorKindConverter& other) = delete;
    void operator=(const LocatorKindConverter&) = delete;
    static LocatorKindConverter* GetInstance();

    DDS_Long ConvertLocatorkindFromDalToRtidds(dal_locator_kind_t d_kind);
};

#endif  // _DAL_RTICONNEXTDDS_DATA_CONVERTER_HPP_