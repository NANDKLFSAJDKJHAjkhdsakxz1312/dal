/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_WRITE_PARAMS_H_
#define _DAL_WRITE_PARAMS_H_

#include "dal/guid.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file write_params.h
 * @brief Structures in this file is only useful in FastDDS
 */
typedef struct dal_seq_num_s
{
    int32_t high;
    uint32_t low;
} dal_seq_num_t;

typedef struct dal_sample_identity_s
{
    dal_guid_t writer_guid;
    dal_seq_num_t sequence_number;
} dal_sample_identity_t;

typedef struct dal_write_params_s
{
    dal_sample_identity_t sample_identity;
    dal_sample_identity_t related_sample_identity;
} dal_write_params_t;

#ifdef __cplusplus
}
#endif

#endif  // _DAL_WRITE_PARAMS_H_