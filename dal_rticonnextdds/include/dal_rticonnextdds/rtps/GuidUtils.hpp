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

#ifndef _DAL_RTICONNEXTDDS_GUID_UTILS_HPP_
#define _DAL_RTICONNEXTDDS_GUID_UTILS_HPP_

#include <string>
#include "dal/guid.h"

std::string convertDalGuidToString(dal_guid_t* guid);

#endif // _DAL_RTICONNEXTDDS_GUID_UTILS_HPP_