/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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

int32_t LocatorKindConverter::ConvertLocatorkindFromDalToCyclonedds(dal_locator_kind_t d_kind)
{
    int32_t c_kind = NN_LOCATOR_KIND_INVALID;
    switch (d_kind) {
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
