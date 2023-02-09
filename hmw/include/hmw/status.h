#ifndef __HMW_STATUS__
#define __HMW_STATUS__

#include "rmw/base_type.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef unsigned long StatusMask;

typedef unsigned long SampleStateMask;
const SampleStateMask ANY_SAMPLE_STATE = 0xffff;

typedef unsigned long ViewStateMask;
const ViewStateMask ANY_VIEW_STATE = 0xffff;

typedef unsigned long InstanceStateMask;
const InstanceStateMask ANY_INSTANCE_STATE = 0xffff;
const InstanceStateMask NOT_ALIVE_INSTANCE_STATE = 0x006;

struct InconsistentTopicStatus
{
    long total_count;
    long total_count_change;
};
struct SampleLostStatus
{
    long total_count;
    long total_count_change;
};
enum SampleRejectedStatusKind
{
    NOT_REJECTED,
    REJECTED_BY_INSTANCES_LIMIT,
    REJECTED_BY_SAMPLES_LIMIT,
    REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT
};
struct SampleRejectedStatus
{
    long total_count;
    long total_count_change;
    SampleRejectedStatusKind last_reason;
    InstanceHandle_t last_instance_handle;
};
struct LivelinessLostStatus
{
    long total_count;
    long total_count_change;
};
struct LivelinessChangedStatus
{
    long alive_count;
    long not_alive_count;
    long alive_count_change;
    long not_alive_count_change;
    InstanceHandle_t last_publication_handle;
};
struct OfferedDeadlineMissedStatus
{
    long total_count;
    long total_count_change;
    InstanceHandle_t last_instance_handle;
};
struct RequestedDeadlineMissedStatus
{
    long total_count;
    long total_count_change;
    InstanceHandle_t last_instance_handle;
};
struct QosPolicyCount
{
    QosPolicyId_t policy_id;
    long count;
};
typedef SEQUENCE(QosPolicyCount, 255) QosPolicyCountSeq;
struct OfferedIncompatibleQosStatus
{
    long total_count;
    long total_count_change;
    QosPolicyId_t last_policy_id;
    QosPolicyCountSeq policies;
};
struct RequestedIncompatibleQosStatus
{
    long total_count;
    long total_count_change;
    QosPolicyId_t last_policy_id;
    QosPolicyCountSeq policies;
};
struct PublicationMatchedStatus
{
    long total_count;
    long total_count_change;
    long current_count;
    long current_count_change;
    InstanceHandle_t last_subscription_handle;
};
struct SubscriptionMatchedStatus
{
    long total_count;
    long total_count_change;
    long current_count;
    long current_count_change;
    InstanceHandle_t last_publication_handle;
};
#ifdef __cplusplus
}
#endif

#endif // __HMW_STATUS__