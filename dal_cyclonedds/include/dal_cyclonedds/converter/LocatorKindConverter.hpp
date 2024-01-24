/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_DATA_CONVERTER_HPP_
#define _DAL_CYCLONEDDS_DATA_CONVERTER_HPP_

#include "dds/dds.h"
#include "dds/ddsi/q_protocol.h"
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

    int32_t ConvertLocatorkindFromDalToCyclonedds(dal_locator_kind_t d_kind);
};

#endif  // _DAL_CYCLONEDDS_DATA_CONVERTER_HPP_