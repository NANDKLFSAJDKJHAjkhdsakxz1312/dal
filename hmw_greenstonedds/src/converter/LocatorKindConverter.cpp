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

#include "hmw_greenstonedds/converter/LocatorKindConverter.hpp"

LocatorKindConverter* LocatorKindConverter::singleton_ = nullptr;

LocatorKindConverter::LocatorKindConverter() {}

LocatorKindConverter* LocatorKindConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new LocatorKindConverter();
    }
    return singleton_;
}

int32_t LocatorKindConverter::ConvertLocatorkindFromHmwToFastdds(hmw_locator_kind_t h_locator_kind)
{
    int g_locator_kind = LOCATOR_KIND_INVALID;

    switch (h_locator_kind) {
        case HMW_LOCATOR_KIND_UDPv4:
            g_locator_kind = LOCATOR_KIND_UDPv4;
            break;
        case HMW_LOCATOR_KIND_UDPv6:
            g_locator_kind = LOCATOR_KIND_UDPv6;
            break;
        case HMW_LOCATOR_KIND_TCPv4:
            g_locator_kind = LOCATOR_KIND_TCPv4;
            break;
        case HMW_LOCATOR_KIND_TCPv6:
            g_locator_kind = LOCATOR_KIND_TCPv6;
            break;
        case HMW_LOCATOR_KIND_SHM:
            g_locator_kind = LOCATOR_KIND_SHM;
            break;
        default:
            g_locator_kind = LOCATOR_KIND_INVALID;
            break;
    }
    return g_locator_kind;
}
