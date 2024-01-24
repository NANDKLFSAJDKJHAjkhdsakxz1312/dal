/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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