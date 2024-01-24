/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_INSTANCE_HANDLE_H_
#define _DAL_INSTANCE_HANDLE_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct dal_instance_handle_s
{
    uint32_t segment_0_;  // low
    uint32_t segment_1_;
    uint32_t segment_2_;
    uint32_t segment_3_;  // high
} dal_instance_handle_t;

#ifdef __cplusplus
}
#endif

#endif  // _DAL_INSTANCE_HANDLE_H_