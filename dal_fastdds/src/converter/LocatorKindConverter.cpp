/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/converter/LocatorKindConverter.hpp"

LocatorKindConverter* LocatorKindConverter::singleton_ = nullptr;

LocatorKindConverter::LocatorKindConverter() {}

LocatorKindConverter* LocatorKindConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new LocatorKindConverter();
    }
    return singleton_;
}

int32_t LocatorKindConverter::ConvertLocatorkindFromDalToFastdds(dal_locator_kind_t d_kind)
{
    int f_kind = LOCATOR_KIND_INVALID;

    switch (d_kind) {
        case DAL_LOCATOR_KIND_UDPv4:
            f_kind = LOCATOR_KIND_UDPv4;
            break;
        case DAL_LOCATOR_KIND_UDPv6:
            f_kind = LOCATOR_KIND_UDPv6;
            break;
        case DAL_LOCATOR_KIND_TCPv4:
            f_kind = LOCATOR_KIND_TCPv4;
            break;
        case DAL_LOCATOR_KIND_TCPv6:
            f_kind = LOCATOR_KIND_TCPv6;
            break;
        case DAL_LOCATOR_KIND_SHM:
            f_kind = LOCATOR_KIND_SHM;
            break;
        default:
            f_kind = LOCATOR_KIND_INVALID;
            break;
    }
    return f_kind;
}
