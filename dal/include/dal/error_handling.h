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

#ifndef _DAL_ERROR_HANDLING_H_
#define _DAL_ERROR_HANDLING_H_

#ifdef __cplusplus
extern "C" {
#endif

#define DAL_CHECK_ARGUMENT_FOR_NULL(arg, ret)                                                      \
    DAL_CHECK_FOR_NULL_WITH_MSG(arg, #arg "argument is null", return ret)

#define DAL_CHECK_FOR_NULL_WITH_MSG(value, msg, proc)                                              \
    do {                                                                                           \
        if (NULL == value) {                                                                       \
            DAL_SET_ERROR_MSG(msg);                                                                \
            proc;                                                                                  \
        }                                                                                          \
    } while (0)

#define DAL_SET_ERROR_MSG(msg)

#ifdef __cplusplus
}
#endif

#endif  // _DAL_ERROR_HANDLING_H_