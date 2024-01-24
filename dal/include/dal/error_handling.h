/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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