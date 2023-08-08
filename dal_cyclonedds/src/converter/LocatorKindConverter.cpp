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

#include "dal_cyclonedds/converter/LocatorKindConverter.hpp"

LocatorKindConverter* LocatorKindConverter::singleton_ = nullptr;

LocatorKindConverter::LocatorKindConverter() {}

LocatorKindConverter* LocatorKindConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new LocatorKindConverter();
    }
    return singleton_;
}

int32_t LocatorKindConverter::ConvertLocatorkindFromDalToCyclonedds(dal_locator_kind_t h_kind)
{
    int32_t c_kind = NN_LOCATOR_KIND_INVALID;
    switch (h_kind) {
        case DAL_LOCATOR_KIND_UDPv4:
            c_kind = NN_LOCATOR_KIND_UDPv4;
            break;
        case DAL_LOCATOR_KIND_UDPv6:
            c_kind = NN_LOCATOR_KIND_UDPv6;
            break;
        case DAL_LOCATOR_KIND_TCPv4:
            c_kind = NN_LOCATOR_KIND_TCPv4;
            break;
        case DAL_LOCATOR_KIND_TCPv6:
            c_kind = NN_LOCATOR_KIND_TCPv6;
            break;
        case DAL_LOCATOR_KIND_SHM:
            c_kind = NN_LOCATOR_KIND_SHEM;
            break;
        default:
            c_kind = NN_LOCATOR_KIND_INVALID;
            break;
    }
    return c_kind;
}
