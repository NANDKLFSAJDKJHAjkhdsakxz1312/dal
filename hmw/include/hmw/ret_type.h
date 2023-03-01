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

#ifndef _HMW_RET_TYPES_H_
#define _HMW_RET_TYPES_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum ReturnCode_e
{
    HMW_RETCODE_OK = 0,
    HMW_RETCODE_ERROR = 1,
    HMW_RETCODE_UNSUPPORTED = 2,
    HMW_RETCODE_BAD_PARAMETER = 3,
    HMW_RETCODE_PRECONDITION_NOT_MET = 4,
    HMW_RETCODE_OUT_OF_RESOURCES = 5,
    HMW_RETCODE_NOT_ENABLED = 6,
    HMW_RETCODE_IMMUTABLE_POLICY = 7,
    HMW_RETCODE_INCONSISTENT_POLICY = 8,
    HMW_RETCODE_ALREADY_DELETED = 9,
    HMW_RETCODE_TIMEOUT = 10,
    HMW_RETCODE_NO_DATA = 11,
    HMW_RETCODE_ILLEGAL_OPERATION = 12,
    HMW_RETCODE_RESERVED = 13
} hmw_ret_t;

#ifdef __cplusplus
}
#endif

#endif  // _HMW_RET_TYPES_H_
