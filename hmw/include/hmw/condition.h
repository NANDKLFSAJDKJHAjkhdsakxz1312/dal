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

#ifndef _HMW_CONDITION_H_
#define _HMW_CONDITION_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "hmw/base_type.h"
#include "hmw/status.h"
#include "hmw/hmw_string.h"
#include "hmw/string_sequence.h"

// GUARD CONDITION
typedef struct hmw_guard_condition_s
{
    void* handle_;
} hmw_guard_condition_t;

hmw_ret_t hmw_guard_condition_set_trigger_value(hmw_guard_condition_t* gc,
                                                BOOLEAN value);

// STATUS CONDITION
typedef struct hmw_status_condition_s
{
    void* handle_;
} hmw_status_condition_t;

hmw_status_mask_t
hmw_status_condition_get_enabled_statuses(hmw_status_condition_t* sc);
hmw_ret_t hmw_status_condition_set_enabled_statuses(hmw_status_condition_t* sc,
                                                    hmw_status_mask_t mask);

// READ CONDITION
typedef struct hmw_read_condition_s
{
    void* handle_;
} hmw_read_condition_t;

hmw_sample_state_mask_t
hmw_read_condition_get_sample_state_mask(hmw_read_condition_t* rc);
hmw_view_state_mask_t
hmw_read_condition_get_view_state_mask(hmw_read_condition_t* rc);
hmw_instance_mask_t
hmw_read_condition_get_instance_state_mask(hmw_read_condition_t* rc);
hmw_datareader_t* hmw_read_condition_get_datareader(hmw_read_condition_t* rc);

typedef struct hmw_query_condition_s
{
    void* handle_;
} hmw_query_condition_t;

string_t* get_query_expression(hmw_query_condition_t* qc);
hmw_ret_t get_query_parameters(hmw_query_condition_t* qc,
                               StringSeq_t* query_parameters);
hmw_ret_t
set_query_parameters(hmw_query_condition_t* qc StringSeq_t* query_parameters);

#ifdef __cplusplus
}
#endif

#endif  // _HMW_CONDITION_H_
