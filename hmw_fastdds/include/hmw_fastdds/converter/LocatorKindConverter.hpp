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

#ifndef _DATA_CONVERT_HPP_
#define _DATA_CONVERT_HPP_

#include "hmw/locator.h"

class LocatorkindConverter
{
protected:
    LocatorkindConverter();
    static LocatorkindConverter* singleton_;

public:
    LocatorkindConverter(LocatorkindConverter& other) = delete;
    void operator=(const LocatorkindConverter&) = delete;
    static LocatorkindConverter* GetInstance();

    int32_t ConvertLocatorkindFromHmwToFastdds(hmw_locator_kind_t h_kind);
};

#endif  // _DATA_CONVERT_HPP_