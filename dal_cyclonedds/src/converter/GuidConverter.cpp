/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_cyclonedds/converter/GuidConverter.hpp"

GuidConverter* GuidConverter::singleton_ = nullptr;

GuidConverter::GuidConverter() {}

GuidConverter* GuidConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new GuidConverter();
    }
    return singleton_;
}

void GuidConverter::ConvertGuidFromCycloneddsToDal(const ddsi_guid_t* c_guid, dal_guid_t* d_guid)
{
    memset(d_guid, 0, GUID_SIZE);
    memcpy(d_guid->guidprefix.value, c_guid->prefix.s, GUIDPREFIX_SIZE);
    memcpy(d_guid->entity_id.value, (uint8_t*)&(c_guid->entityid.u), ENTITYID_SIZE);
}

void GuidConverter::ConvertGuidFromDalToCyclonedds(dal_guid_t* d_guid, ddsi_guid_t* c_guid)
{
    memset(c_guid, 0, GUID_SIZE);
    memcpy(c_guid->prefix.s, d_guid->guidprefix.value, GUIDPREFIX_SIZE);
    memcpy((uint8_t*)&(c_guid->entityid.u), d_guid->entity_id.value, ENTITYID_SIZE);
}
