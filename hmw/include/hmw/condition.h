#ifndef HMW_CONDITION_H_
#define HMW_CONDITION_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "hmw/base_type.h"
#include "hmw/status.h"

// GUARD CONDITION
typedef struct hmw_guard_condition_s {
    void * handle_;
} hmw_guard_condition_t;

hmw_ReturnCode_t hmw_guard_condition_set_trigger_value(
    hmw_guard_condition_t * gc,
    boolean value);

// STATUS CONDITION
typedef struct hmw_status_condition_s {
    void * handle_;
} hmw_status_condition_t;

StatusMask_t hmw_status_condition_get_enabled_statuses(hmw_status_condition_t * sc);
hmw_ReturnCode_t hmw_status_condition_set_enabled_statuses(
    hmw_status_condition_t * sc,
    StatusMask_t mask);

// READ CONDITION
typedef struct hmw_read_condition_s {
    void * handle_;
} hmw_read_condition_t;

SampleStateMask hmw_read_condition_get_sample_state_mask(hmw_read_condition_t * rc);
ViewStateMask hmw_read_condition_get_view_state_mask(hmw_read_condition_t * rc);
InstanceStateMask hmw_read_condition_get_instance_state_mask(hmw_read_condition_t * rc);
hmw_datareader_t * hmw_read_condition_get_datareader(hmw_read_condition_t * rc);

typedef struct hmw_query_condition_s {
    void * handle_;
} hmw_query_condition_t;

STRING get_query_expression(hmw_query_condition_t * qc);
hmw_ReturnCode_t get_query_parameters(
    hmw_query_condition_t * qc,
    StringSeq query_parameters);
hmw_ReturnCode_t set_query_parameters(
    hmw_query_condition_t * qc
    StringSeq query_parameters);

#ifdef __cplusplus
}
#endif

#endif  // HMW_CONDITION_H_
