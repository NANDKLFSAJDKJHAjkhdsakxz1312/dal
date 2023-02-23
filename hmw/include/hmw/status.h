/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#ifndef __HMW_STATUS__
#define __HMW_STATUS__

#include "hmw/base_type.h"
#include "hmw/qos_policy.h"
#include "hmw/instance_handle.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef unsigned long hmw_status_mask_t;
#define HMW_ANY_STATUS (hmw_status_mask_t)(0xffff)

typedef unsigned long hmw_sample_state_mask_t;
#define HMW_ANY_SAMPLE_STATE (hmw_sample_state_mask_t)(0xffff)

typedef unsigned long hmw_view_state_mask_t;
#define HMW_ANY_VIEW_STATE (hmw_view_state_mask_t)(0xffff)

typedef unsigned long hmw_instance_mask_t;
// #define HMW_ANY_INSTANCE_STATE (hmw_instance_mask_t)(0xffff)
// #define HMW_NOT_ALIVE_INSTANCE_STATE (hmw_instance_mask_t)(0x006)

typedef struct hmw_inconsistent_topic_status_t
{
    long total_count;
    long total_count_change;
} hmw_inconsistent_topic_status_t;

typedef struct hmw_sample_lost_status_t
{
    long total_count;
    long total_count_change;
} hmw_sample_lost_status_t;

typedef enum hmw_sample_rejected_status_kind_e
{
    HMW_NOT_REJECTED,
    HMW_REJECTED_BY_INSTANCES_LIMIT,
    HMW_REJECTED_BY_SAMPLES_LIMIT,
    HMW_REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT
} hmw_sample_rejected_status_kind_t;

typedef struct hmw_sample_rejected_status_t
{
    long total_count;
    long total_count_change;
    hmw_sample_rejected_status_kind_t last_reason;
    hmw_instance_handle_t last_instance_handle;
} hmw_sample_rejected_status_t;

typedef struct hmw_liveliness_lost_status_t
{
    long total_count;
    long total_count_change;
} hmw_liveliness_lost_status_t;

typedef struct hmw_liveliness_changed_status_t
{
    long alive_count;
    long not_alive_count;
    long alive_count_change;
    long not_alive_count_change;
    hmw_instance_handle_t last_publication_handle;
} hmw_liveliness_changed_status_t;

typedef struct hmw_offered_deadline_missed_status_t
{
    long total_count;
    long total_count_change;
    hmw_instance_handle_t last_instance_handle;
} hmw_offered_deadline_missed_status_t;

typedef struct hmw_requested_deadline_missed_status_t
{
    long total_count;
    long total_count_change;
    hmw_instance_handle_t last_instance_handle;
} hmw_requested_deadline_missed_status_t;

struct QosPolicyCount
{
    enum hmw_qos_policy_e policy_id;
    long count;
};

typedef SEQUENCE(QosPolicyCount) QosPolicyCountSeq;

typedef struct hmw_offered_incompatible_qos_status_t
{
    long total_count;
    long total_count_change;
    enum hmw_qos_policy_e last_policy_id;
    QosPolicyCountSeq policies;
} hmw_offered_incompatible_qos_status_t;

typedef struct hmw_requested_incompatible_qos_status_t
{
    long total_count;
    long total_count_change;
    enum hmw_qos_policy_e last_policy_id;
    QosPolicyCountSeq policies;
} hmw_requested_incompatible_qos_status_t;

typedef struct hmw_publication_matched_status_t
{
    long total_count;
    long total_count_change;
    long current_count;
    long current_count_change;
    hmw_instance_handle_t last_subscription_handle;
} hmw_publication_matched_status_t;

typedef struct hmw_subscription_matched_status_t
{
    long total_count;
    long total_count_change;
    long current_count;
    long current_count_change;
    hmw_instance_handle_t last_publication_handle;
} hmw_subscription_matched_status_t;

#ifdef __cplusplus
}
#endif

#endif // __HMW_STATUS__