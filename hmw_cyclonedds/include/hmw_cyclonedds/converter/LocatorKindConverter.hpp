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

#ifndef _HMW_CYCLONEDDS_DATA_CONVERTER_HPP_
#define _HMW_CYCLONEDDS_DATA_CONVERTER_HPP_

#include "cyclonedds/dds/dds.h"
#include "cyclonedds/dds/ddsi/q_protocol.h"
#include "hmw/locator.h"

class LocatorKindConverter
{
protected:
    LocatorKindConverter();
    static LocatorKindConverter* singleton_;

public:
    LocatorKindConverter(LocatorKindConverter& other) = delete;
    void operator=(const LocatorKindConverter&) = delete;
    static LocatorKindConverter* GetInstance();

    int32_t ConvertLocatorkindFromHmwToCyclonedds(hmw_locator_kind_t h_kind);
};

#endif  // _HMW_CYCLONEDDS_DATA_CONVERTER_HPP_