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

#ifndef _DAL_GREENSTONEDDS_STRING_UTILS_HPP_
#define _DAL_GREENSTONEDDS_STRING_UTILS_HPP_

#include <string>
#include <vector>
#include "dal/base_type.h"

uint32_t GetStringLengthInByteArray(octet* address);
void trim(std::string& s);
std::vector<std::string> Split(std::string s, const char ch);

#endif  // _DAL_GREENSTONEDDS_STRING_UTILS_HPP_