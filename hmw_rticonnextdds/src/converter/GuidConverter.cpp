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

#include "hmw_rticonnextdds/converter/GuidConverter.hpp"

GuidConverter* GuidConverter::singleton_ = nullptr;

GuidConverter::GuidConverter() {}

GuidConverter* GuidConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new GuidConverter();
    }
    return singleton_;
}

void GuidConverter::ConvertGuidFromRtiddsToHmw(const DDS_GUID_t* r_guid, hmw_guid_t* h_guid)
{
    memset(h_guid, 0, GUID_SIZE);
    memcpy(h_guid->guidprefix.value, r_guid->value, GUIDPREFIX_SIZE);
    memcpy(h_guid->entity_id.value, r_guid->value + GUIDPREFIX_SIZE, ENTITYID_SIZE);
}

void GuidConverter::ConvertGuidFromHmwToRtidds(hmw_guid_t* h_guid, DDS_GUID_t* r_guid)
{
    memset(r_guid, 0, GUID_SIZE);
    memcpy(r_guid->value, h_guid->guidprefix.value, GUIDPREFIX_SIZE);
    memcpy(r_guid->value + GUIDPREFIX_SIZE, h_guid->entity_id.value, ENTITYID_SIZE);
}
