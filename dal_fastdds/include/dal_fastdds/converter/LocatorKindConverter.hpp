/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DATA_CONVERTER_HPP_
#define _DAL_FASTDDS_DATA_CONVERTER_HPP_

#include "dal/locator.h"
#include <fastdds/rtps/common/Locator.h>

class LocatorKindConverter
{
protected:
    LocatorKindConverter();
    static LocatorKindConverter* singleton_;

public:
    LocatorKindConverter(LocatorKindConverter& other) = delete;
    void operator=(const LocatorKindConverter&) = delete;
    static LocatorKindConverter* GetInstance();

    int32_t ConvertLocatorkindFromDalToFastdds(dal_locator_kind_t d_kind);
};

#endif  // _DAL_FASTDDS_DATA_CONVERTER_HPP_