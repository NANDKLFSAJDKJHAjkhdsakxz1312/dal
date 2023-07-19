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

#ifndef _HMW_RTICONNEXTDDS_RET_TYPE_CONVERTER_HPP_
#define _HMW_RTICONNEXTDDS_RET_TYPE_CONVERTER_HPP_

#include "ndds/dds_c/dds_c_infrastructure.h"
#include "hmw/ret_type.h"

class RetTypeConverter
{
protected:
    RetTypeConverter();
    static RetTypeConverter* singleton_;

public:
    RetTypeConverter(RetTypeConverter& other) = delete;
    void operator=(const RetTypeConverter&) = delete;
    static RetTypeConverter* GetInstance();

    hmw_ret_t ConvertRetFromRtiddsToHmw(DDS_ReturnCode_t r_ret);
};

#endif  // _HMW_RTICONNEXTDDS_RET_TYPE_CONVERTER_HPP_