/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_GUID_CONVERTER_HPP_
#define _DAL_FASTDDS_GUID_CONVERTER_HPP_

#include "dal/guid.h"
#include <fastdds/rtps/common/Guid.h>

using namespace eprosima::fastrtps::rtps;

class GuidConverter
{
protected:
    GuidConverter();
    static GuidConverter* singleton_;

public:
    GuidConverter(GuidConverter& other) = delete;
    void operator=(const GuidConverter&) = delete;
    static GuidConverter* GetInstance();

    void ConvertGuidFromFastddsToDal(const GUID_t* f_guid, dal_guid_t* d_guid);
    void ConvertGuidFromDalToFastdds(dal_guid_t* d_guid, GUID_t* f_guid);
};

#endif  // _DAL_FASTDDS_GUID_CONVERTER_HPP_