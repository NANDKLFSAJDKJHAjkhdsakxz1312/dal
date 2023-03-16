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

#include "hmw_fastdds/converter/GuidConverter.hpp"

GuidConverter* GuidConverter::singleton_ = nullptr;

GuidConverter::GuidConverter() {}

GuidConverter* GuidConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new GuidConverter();
    }
    return singleton_;
}

void GuidConverter::ConvertGuidFromFastddsToHmw(const GUID_t* f_guid,
                                                hmw_guid_t* h_guid)
{
    memcpy(h_guid->guidprefix.value, f_guid->guidPrefix.value, GUIDPREFIX_SIZE);
    memcpy(h_guid->entity_id.value, f_guid->entityId.value, ENTITYID_SIZE);
}

void GuidConverter::ConvertGuidFromHmwToFastdds(hmw_guid_t* h_guid,
                                                GUID_t* f_guid)
{
    memcpy(f_guid->guidPrefix.value, h_guid->guidprefix.value, GUIDPREFIX_SIZE);
    memcpy(f_guid->entityId.value, h_guid->entity_id.value, ENTITYID_SIZE);
}
