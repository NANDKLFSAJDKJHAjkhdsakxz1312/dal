/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/converter/GuidConverter.hpp"

GuidConverter* GuidConverter::singleton_ = nullptr;

GuidConverter::GuidConverter() {}

GuidConverter* GuidConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new GuidConverter();
    }
    return singleton_;
}

void GuidConverter::ConvertGuidFromFastddsToDal(const GUID_t* f_guid, dal_guid_t* d_guid)
{
    memcpy(d_guid->guidprefix.value, f_guid->guidPrefix.value, GUIDPREFIX_SIZE);
    memcpy(d_guid->entity_id.value, f_guid->entityId.value, ENTITYID_SIZE);
}

void GuidConverter::ConvertGuidFromDalToFastdds(dal_guid_t* d_guid, GUID_t* f_guid)
{
    memcpy(f_guid->guidPrefix.value, d_guid->guidprefix.value, GUIDPREFIX_SIZE);
    memcpy(f_guid->entityId.value, d_guid->entity_id.value, ENTITYID_SIZE);
}
