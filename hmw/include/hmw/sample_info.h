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

#ifndef _HMW_SAMPLE_INFO_H_
#define _HMW_SAMPLE_INFO_H_

#include <stdint.h>
#include <stddef.h>
#include "base_type.h"
#include "hmw/instance_handle.h"
#include "hmw/write_params.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hmw_sample_state_kind
{
    HMW_READ_SAMPLE_STATE = 0x0001 << 0,
    HMW_NOT_READ_SAMPLE_STATE = 0x0001 << 1
} hmw_sample_state_kind_e;

typedef enum hmw_view_state_kind
{
    HMW_NEW_VIEW_STATE = 0x0001 << 0,
    HMW_NOT_NEW_VIEW_STATE = 0x0001 << 1
} hmw_view_state_kind_e;

typedef enum hmw_instance_state_kind
{
    HMW_ALIVE_INSTANCE_STATE = 0x0001 << 0,
    HMW_NOT_ALIVE_DISPOSED_INSTANCE_STATE = 0x0001 << 1,
    HMW_NOT_ALIVE_NO_WRITERS_INSTANCE_STATE = 0x0001 << 2
} hmw_instance_state_kind_e;

typedef struct hmw_sample_info
{
    hmw_sample_state_kind_e sample_state;
    hmw_view_state_kind_e view_state;
    hmw_instance_state_kind_e instance_state;
    hmw_time_t source_timestamp;
    hmw_instance_handle_t instance_handle;
    hmw_instance_handle_t publication_handle;
    int32_t disposed_generation_count;
    int32_t no_writers_generation_count;
    int32_t sample_rank;
    int32_t generation_rank;
    int32_t absolute_generation_rank;
    BOOLEAN valid_data;

    // Compatible with FastDDS, only useful in FastDDS
    hmw_sample_identity_t sample_identity;
    hmw_sample_identity_t related_sample_identity;

} hmw_sample_info_t;

typedef SEQUENCE(hmw_sample_info_t) hmw_sample_info_seq_t;

#ifdef __cplusplus
}
#endif

#endif  // _HMW_SAMPLE_INFO_H_