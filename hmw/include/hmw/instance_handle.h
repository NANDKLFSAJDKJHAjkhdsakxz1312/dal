/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#ifndef __INSTANCE_HANDLE_H__
#define __INSTANCE_HANDLE_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct hmw_instance_handle_s
{
    uint32_t segment_0_;
    uint32_t segment_1_;
    uint32_t segment_2_;
    uint32_t segment_3_;
} hmw_instance_handle_t;

#ifdef __cplusplus
}
#endif

#endif  // __INSTANCE_HANDLE_H__