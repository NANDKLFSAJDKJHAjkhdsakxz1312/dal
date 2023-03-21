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

#ifndef _HMW_WRITE_PARAMS_H_
#define _HMW_WRITE_PARAMS_H_

#include "hmw/guid.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file write_params.h
 * @brief Structures in this file is only useful in FastDDS
 */
typedef struct hmw_seq_num_s
{
    int32_t high;
    uint32_t low;
} hmw_seq_num_t;

typedef struct hmw_sample_identity_s
{
    hmw_guid_t writer_guid;
    hmw_seq_num_t sequence_number;
} hmw_sample_identity_t;

typedef struct hmw_write_params_s
{
    hmw_sample_identity_t sample_identity;
    hmw_sample_identity_t related_sample_identity;
} hmw_write_params_t;

#ifdef __cplusplus
}
#endif

#endif  // _HMW_WRITE_PARAMS_H_