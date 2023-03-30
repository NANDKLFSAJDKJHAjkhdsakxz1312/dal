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

#include <iostream>
#include <string>
#include "hmw_greenstonedds/converter/GuidConverter.hpp"

using namespace gstone::core;

GuidConverter* GuidConverter::singleton_ = nullptr;

GuidConverter::GuidConverter() {}

GuidConverter* GuidConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new GuidConverter();
    }
    return singleton_;
}

hmw_guid_t GuidConverter::ConvertGuidFromGsddsToHmw(const gstone::core::GUID& g_guid)
{
    hmw_guid_t guid;
    unsigned char oct[16];
    g_guid.toOctect16(oct);
    memcpy(&guid, oct, GUID_SIZE);
    return guid;
}

gstone::core::GUID GuidConverter::FetchGuidFromInstanceHandle(const DDS::InstanceHandle_t &g_instance_handle)
{
    gstone::core::GUID g_guid;
    memcpy(g_guid.guidPrefix.value, g_instance_handle.value, 12);
    memcpy(g_guid.entityId.entityKey, &g_instance_handle.value[12], 3);
    memcpy(&g_guid.entityId.entityKind, &g_instance_handle.value[15], 1);
    return g_guid;
}