#ifndef __HMW_STATUS__
#define __HMW_STATUS__

#include "hmw/base_type.h"
#include "hmw/qos_policy.h"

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
#define HMW_ANY_INSTANCE_STATE (hmw_instance_mask_t)(0xffff)
#define HMW_NOT_ALIVE_INSTANCE_STATE (hmw_instance_mask_t)(0x006)

typedef struct InconsistentTopicStatus_t
{
    long total_count;
    long total_count_change;
} InconsistentTopicStatus_t;
typedef struct SampleLostStatus_t
{
    long total_count;
    long total_count_change;
} SampleLostStatus_t;
typedef enum SampleRejectedStatusKind
{
    NOT_REJECTED,
    REJECTED_BY_INSTANCES_LIMIT,
    REJECTED_BY_SAMPLES_LIMIT,
    REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT
} SampleRejectedStatusKind;
typedef struct SampleRejectedStatus_t
{
    long total_count;
    long total_count_change;
    SampleRejectedStatusKind last_reason;
    InstanceHandle_t last_instance_handle;
} SampleRejectedStatus_t;
typedef struct LivelinessLostStatus_t
{
    long total_count;
    long total_count_change;
} LivelinessLostStatus_t;
typedef struct LivelinessChangedStatus_t
{
    long alive_count;
    long not_alive_count;
    long alive_count_change;
    long not_alive_count_change;
    InstanceHandle_t last_publication_handle;
} LivelinessChangedStatus_t;
typedef struct OfferedDeadlineMissedStatus_t
{
    long total_count;
    long total_count_change;
    InstanceHandle_t last_instance_handle;
} OfferedDeadlineMissedStatus_t;
typedef struct RequestedDeadlineMissedStatus_t
{
    long total_count;
    long total_count_change;
    InstanceHandle_t last_instance_handle;
} RequestedDeadlineMissedStatus_t;
struct QosPolicyCount
{
    enum QosPolicyId_t policy_id;
    long count;
};

typedef SEQUENCE(QosPolicyCount) QosPolicyCountSeq;

typedef struct OfferedIncompatibleQosStatus_t
{
    long total_count;
    long total_count_change;
    enum QosPolicyId_t last_policy_id;
    QosPolicyCountSeq policies;
} OfferedIncompatibleQosStatus_t;
typedef struct RequestedIncompatibleQosStatus_t
{
    long total_count;
    long total_count_change;
    enum QosPolicyId_t last_policy_id;
    QosPolicyCountSeq policies;
} RequestedIncompatibleQosStatus_t;
typedef struct PublicationMatchedStatus_t
{
    long total_count;
    long total_count_change;
    long current_count;
    long current_count_change;
    InstanceHandle_t last_subscription_handle;
} PublicationMatchedStatus_t;
typedef struct SubscriptionMatchedStatus_t
{
    long total_count;
    long total_count_change;
    long current_count;
    long current_count_change;
    InstanceHandle_t last_publication_handle;
} SubscriptionMatchedStatus_t;

#ifdef __cplusplus
}
#endif

#endif // __HMW_STATUS__