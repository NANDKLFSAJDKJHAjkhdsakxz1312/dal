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

#include <iomanip>
#include <sstream>
#include "dal_fastdds/rtps/GuidUtils.hpp"

std::string convertDalGuidToString(dal_guid_t* guid)
{
    int i;
    std::stringstream ss;
    for (i = 0; i < GUIDPREFIX_SIZE; i++) {
        ss << std::hex << std::setfill('0') << std::setw(2) << (int)(guid->guidprefix.value[i]);
    }
    for (i = 0; i < ENTITYID_SIZE; i++) {
        ss << std::hex << std::setfill('0') << std::setw(2) << (int)(guid->entity_id.value[i]);
    }
    return ss.str();
}