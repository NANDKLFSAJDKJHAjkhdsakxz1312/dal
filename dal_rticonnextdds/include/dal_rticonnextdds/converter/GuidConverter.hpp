/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_GUID_CONVERTER_HPP_
#define _DAL_RTICONNEXTDDS_GUID_CONVERTER_HPP_

#include "ndds/ndds_c.h"
#include "ndds/dds_c/dds_c_infrastructure.h"
#include "dal/guid.h"

class GuidConverter
{
protected:
    GuidConverter();
    static GuidConverter* singleton_;

public:
    GuidConverter(GuidConverter& other) = delete;
    void operator=(const GuidConverter&) = delete;
    static GuidConverter* GetInstance();

    void ConvertGuidFromRtiddsToDal(const DDS_GUID_t* r_guid, dal_guid_t* d_guid);
    void ConvertGuidFromDalToRtidds(dal_guid_t* d_guid, DDS_GUID_t* r_guid);
};

#endif  // _DAL_RTICONNEXTDDS_GUID_CONVERTER_HPP_