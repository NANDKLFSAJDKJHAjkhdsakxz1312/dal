/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_rticonnextdds/utils/StringUtils.hpp"

uint32_t GetStringLengthInByteArray(octet* address)
{
    uint32_t len = 0;
    while (address[len] != 0) {
        len++;
    }
    return len;
}

void trim(std::string& s)
{
    int index = 0;
    if (s.empty())
        return;

    while ((index = s.find(' ', index)) != std::string::npos) {
        s.erase(index, 1);
    }
}

std::vector<std::string> Split(std::string s, const char ch)
{
    int start = 0;
    int len = 0;
    std::vector<std::string> ret;

    trim(s);
    for (int i = 0; i < s.length(); i++) {
        if (s[i] == ch) {
            ret.push_back(s.substr(start, len));
            start = i + 1;
            len = 0;
        }
        else {
            len++;
        }
    }
    if (start < s.length())
        ret.push_back(s.substr(start, len));
    return ret;
}