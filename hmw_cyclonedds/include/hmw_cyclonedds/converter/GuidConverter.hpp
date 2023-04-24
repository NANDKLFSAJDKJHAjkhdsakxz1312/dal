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

#ifndef _HMW_CYCLONEDDS_GUID_CONVERTER_HPP_
#define _HMW_CYCLONEDDS_GUID_CONVERTER_HPP_

#include "cyclonedds/dds/dds.h"
#include "cyclonedds/dds/ddsi/ddsi_guid.h"
#include "hmw/guid.h"

class GuidConverter
{
protected:
    GuidConverter();
    static GuidConverter* singleton_;

public:
    GuidConverter(GuidConverter& other) = delete;
    void operator=(const GuidConverter&) = delete;
    static GuidConverter* GetInstance();

    void ConvertGuidFromCycloneddsToHmw(const ddsi_guid_t* c_guid, hmw_guid_t* h_guid);
    void ConvertGuidFromHmwToCyclonedds(hmw_guid_t* h_guid, ddsi_guid_t* c_guid);
};

#endif  // _HMW_CYCLONEDDS_GUID_CONVERTER_HPP_