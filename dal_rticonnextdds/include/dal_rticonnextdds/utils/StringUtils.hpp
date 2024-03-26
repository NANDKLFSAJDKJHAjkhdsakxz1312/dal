/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_STRING_UTILS_HPP_
#define _DAL_RTICONNEXTDDS_STRING_UTILS_HPP_

#include <string>
#include <vector>
#include "dal/base_type.h"

uint32_t GetStringLengthInByteArray(octet* address);
void trim(std::string& s);
std::vector<std::string> Split(std::string s, const char ch);

#endif  // _DAL_RTICONNEXTDDS_STRING_UTILS_HPP_