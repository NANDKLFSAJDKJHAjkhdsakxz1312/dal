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

#ifndef _DAL_RTICONNEXTDDS_STATUSMASK_CONVERTER_HPP_
#define _DAL_RTICONNEXTDDS_STATUSMASK_CONVERTER_HPP_

#include "ndds/dds_c/dds_c_infrastructure.h"
#include "dal/ret_type.h"
#include "dal/status.h"

class StatusMaskConverter
{
protected:
    StatusMaskConverter();
    static StatusMaskConverter* singleton_;

public:
    StatusMaskConverter(StatusMaskConverter& other) = delete;
    void operator=(const StatusMaskConverter&) = delete;
    static StatusMaskConverter* GetInstance();

    dal_ret_t ConvertStatusMaskFromDalToRtidds(dal_status_mask_t d_mask, DDS_StatusMask* r_mask);
};

#endif  // _DAL_RTICONNEXTDDS_STATUSMASK_CONVERTER_HPP_