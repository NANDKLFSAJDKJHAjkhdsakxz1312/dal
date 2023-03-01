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

#ifndef _STATUSMASK_CONVERTER_HPP_
#define _STATUSMASK_CONVERTER_HPP_

#include "hmw/ret_type.h"
#include "hmw/status.h"

#include <fastdds/dds/core/status/StatusMask.hpp>

using namespace eprosima::fastdds::dds;

class StatusMaskConverter
{
protected:
    StatusMaskConverter();
    static StatusMaskConverter* singleton_;

public:
    StatusMaskConverter(StatusMaskConverter& other) = delete;
    void operator=(const StatusMaskConverter&) = delete;
    static StatusMaskConverter* GetInstance();

    hmw_ret_t ConvertStatusMaskFromHmwToFastdds(hmw_status_mask_t hmask,
                                                StatusMask* fmask);
};

#endif  // _STATUSMASK_CONVERTER_HPP_