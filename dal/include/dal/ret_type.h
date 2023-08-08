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

#ifndef _DAL_RET_TYPES_H_
#define _DAL_RET_TYPES_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum ReturnCode_e
{
    DAL_RETCODE_OK = 0,
    DAL_RETCODE_ERROR = 1,
    DAL_RETCODE_UNSUPPORTED = 2,
    DAL_RETCODE_BAD_PARAMETER = 3,
    DAL_RETCODE_PRECONDITION_NOT_MET = 4,
    DAL_RETCODE_OUT_OF_RESOURCES = 5,
    DAL_RETCODE_NOT_ENABLED = 6,
    DAL_RETCODE_IMMUTABLE_POLICY = 7,
    DAL_RETCODE_INCONSISTENT_POLICY = 8,
    DAL_RETCODE_ALREADY_DELETED = 9,
    DAL_RETCODE_TIMEOUT = 10,
    DAL_RETCODE_NO_DATA = 11,
    DAL_RETCODE_ILLEGAL_OPERATION = 12,
    DAL_RETCODE_RESERVED = 13
} dal_ret_t;

#ifdef __cplusplus
}
#endif

#endif  // _DAL_RET_TYPES_H_
