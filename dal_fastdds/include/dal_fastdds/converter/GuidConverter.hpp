/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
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

    void ConvertGuidFromFastddsToDal(const GUID_t* f_guid, dal_guid_t* h_guid);
    void ConvertGuidFromDalToFastdds(dal_guid_t* h_guid, GUID_t* f_guid);
};

#endif  // _DAL_FASTDDS_GUID_CONVERTER_HPP_