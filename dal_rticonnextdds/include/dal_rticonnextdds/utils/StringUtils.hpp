/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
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