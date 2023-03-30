/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#ifndef _GUID_CONVERT_HPP_
#define _GUID_CONVERT_HPP_

#include <iostream>
#include <string>
#include "hmw/guid.h"
#include <greenstoneDDS/dcps/dds_base_type.h>
#include <greenstoneDDS/rtps/basetypes/Guid.h>

class GuidConverter
{
protected:
    GuidConverter();
    static GuidConverter* singleton_;

public:
    GuidConverter(GuidConverter& other) = delete;
    void operator=(const GuidConverter&) = delete;
    static GuidConverter* GetInstance();

    hmw_guid_t ConvertGuidFromGsddsToHmw(const gstone::core::GUID& g_guid);
    gstone::core::GUID FetchGuidFromInstanceHandle(const DDS::InstanceHandle_t &g_instance_handle);
};

#endif  // _GUID_CONVERT_HPP_