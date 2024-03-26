/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_rticonnextdds/converter/LocatorKindConverter.hpp"

LocatorKindConverter* LocatorKindConverter::singleton_ = nullptr;

LocatorKindConverter::LocatorKindConverter() {}

LocatorKindConverter* LocatorKindConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new LocatorKindConverter();
    }
    return singleton_;
}

DDS_Long LocatorKindConverter::ConvertLocatorkindFromDalToRtidds(dal_locator_kind_t d_kind)
{
    DDS_Long r_kind = DDS_LOCATOR_KIND_INVALID;
    switch (d_kind) {
        case DAL_LOCATOR_KIND_UDPv4:
            r_kind = DDS_LOCATOR_KIND_UDPv4;
            break;
        case DAL_LOCATOR_KIND_UDPv6:
            r_kind = DDS_LOCATOR_KIND_UDPv6;
            break;
        case DAL_LOCATOR_KIND_TCPv4:
            r_kind = DDS_LOCATOR_KIND_TCPV4_LAN;
            break;
        case DAL_LOCATOR_KIND_TCPv6:
            r_kind = DDS_LOCATOR_KIND_INVALID;
            break;
        case DAL_LOCATOR_KIND_SHM:
            r_kind = DDS_LOCATOR_KIND_SHMEM;
            break;
        default:
            r_kind = DDS_LOCATOR_KIND_INVALID;
            break;
    }
    return r_kind;
}
