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

#ifndef _HMW_LOCALHOST_H_
#define _HMW_LOCALHOST_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hmw_localhost_only_e
{
    HMW_LOCALHOST_ONLY_DEFAULT = 0,
    HMW_LOCALHOST_ONLY_ENABLED = 1,
    HMW_LOCALHOST_ONLY_DISABLED = 2,
} hmw_localhost_only_t;

#ifdef __cplusplus
}
#endif

#endif  // _HMW_LOCALHOST_H_
