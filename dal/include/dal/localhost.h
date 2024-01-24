/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_LOCALHOST_H_
#define _DAL_LOCALHOST_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum dal_localhost_only_e
{
    DAL_LOCALHOST_ONLY_DEFAULT = 0,
    DAL_LOCALHOST_ONLY_ENABLED = 1,
    DAL_LOCALHOST_ONLY_DISABLED = 2,
} dal_localhost_only_t;

#ifdef __cplusplus
}
#endif

#endif  // _DAL_LOCALHOST_H_
