/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_GUID_CONVERTER_HPP_
#define _DAL_CYCLONEDDS_GUID_CONVERTER_HPP_

#include "dds/dds.h"
#include "dds/ddsi/ddsi_guid.h"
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

    void ConvertGuidFromCycloneddsToDal(const ddsi_guid_t* c_guid, dal_guid_t* d_guid);
    void ConvertGuidFromDalToCyclonedds(dal_guid_t* d_guid, ddsi_guid_t* c_guid);
};

#endif  // _DAL_CYCLONEDDS_GUID_CONVERTER_HPP_