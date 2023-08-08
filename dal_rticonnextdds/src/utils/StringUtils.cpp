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