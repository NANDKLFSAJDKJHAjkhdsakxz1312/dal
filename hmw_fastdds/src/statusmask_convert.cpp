/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include "hmw_fastdds/statusmask_convert.h"

hmw_ret_t
hmw_convert_statusmask_from_hmw_to_fastdds(
    hmw_status_mask_t hmask,
    StatusMask * fmask)
{
    (*fmask) = StatusMask(hmask);
    return HMW_RETCODE_OK;
}