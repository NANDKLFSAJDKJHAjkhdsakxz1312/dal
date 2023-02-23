/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#ifndef __DATA_CONVERT_H__
#define __DATA_CONVERT_H__

#include "hmw/base_type.h"

#ifdef __cplusplus
extern "C"
{
#endif

void * hmw_convert_data_from_hmw_to_fastdds(Data data);

Data hmw_convert_data_from_fastdds_to_hmw(void* data);

#ifdef __cplusplus
}
#endif
#endif  // __DATA_CONVERT_H__