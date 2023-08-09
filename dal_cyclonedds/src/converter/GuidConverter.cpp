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
