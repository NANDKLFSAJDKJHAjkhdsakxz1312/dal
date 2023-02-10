#ifndef __HMW_QOS_POLICIES__
#define __HMW_QOS_POLICIES__

#include "base_type.h"

#ifdef __cplusplus
extern "C"
{
#endif

enum QosPolicyId_t
{
    INVALID_QOS_POLICY_ID                   = 0,    //< Does not refer to any valid QosPolicy

    // Standard QosPolicies
    USERDATA_QOS_POLICY_ID                  = 1,    //< UserDataQosPolicy
    DURABILITY_QOS_POLICY_ID                = 2,    //< DurabilityQosPolicy
    PRESENTATION_QOS_POLICY_ID              = 3,    //< PresentationQosPolicy
    DEADLINE_QOS_POLICY_ID                  = 4,    //< DeadlineQosPolicy
    LATENCYBUDGET_QOS_POLICY_ID             = 5,    //< LatencyBudgetQosPolicy
    OWNERSHIP_QOS_POLICY_ID                 = 6,    //< OwnershipQosPolicy
    OWNERSHIPSTRENGTH_QOS_POLICY_ID         = 7,    //< OwnershipStrengthQosPolicy
    LIVELINESS_QOS_POLICY_ID                = 8,    //< LivelinessQosPolicy
    TIMEBASEDFILTER_QOS_POLICY_ID           = 9,    //< TimeBasedFilterQosPolicy
    PARTITION_QOS_POLICY_ID                 = 10,   //< PartitionQosPolicy
    RELIABILITY_QOS_POLICY_ID               = 11,   //< ReliabilityQosPolicy
    DESTINATIONORDER_QOS_POLICY_ID          = 12,   //< DestinationOrderQosPolicy
    HISTORY_QOS_POLICY_ID                   = 13,   //< HistoryQosPolicy
    RESOURCELIMITS_QOS_POLICY_ID            = 14,   //< ResourceLimitsQosPolicy
    ENTITYFACTORY_QOS_POLICY_ID             = 15,   //< EntityFactoryQosPolicy
    WRITERDATALIFECYCLE_QOS_POLICY_ID       = 16,   //< WriterDataLifecycleQosPolicy
    READERDATALIFECYCLE_QOS_POLICY_ID       = 17,   //< ReaderDataLifecycleQosPolicy
    TOPICDATA_QOS_POLICY_ID                 = 18,   //< TopicDataQosPolicy
    GROUPDATA_QOS_POLICY_ID                 = 19,   //< GroupDataQosPolicy
    TRANSPORTPRIORITY_QOS_POLICY_ID         = 20,   //< TransportPriorityQosPolicy
    LIFESPAN_QOS_POLICY_ID                  = 21,   //< LifespanQosPolicy
    DURABILITYSERVICE_QOS_POLICY_ID         = 22,   //< DurabilityServiceQosPolicy
};

struct UserDataQosPolicy {
    STRING value;
};
struct TopicDataQosPolicy {
    STRING value;
};
struct GroupDataQosPolicy {
    STRING value;
};
struct TransportPriorityQosPolicy {
    long value;
};
struct LifespanQosPolicy {
    hmw_duration_t duration;
};
typedef enum DurabilityQosPolicyKind {
    VOLATILE_DURABILITY_QOS,
    TRANSIENT_LOCAL_DURABILITY_QOS,
    TRANSIENT_DURABILITY_QOS,
    PERSISTENT_DURABILITY_QOS
} DurabilityQosPolicyKind;

struct DurabilityQosPolicy {
    DurabilityQosPolicyKind kind;
};

typedef enum PresentationQosPolicyAccessScopeKind {
    INSTANCE_PRESENTATION_QOS,
    TOPIC_PRESENTATION_QOS,
    GROUP_PRESENTATION_QOS
} PresentationQosPolicyAccessScopeKind;
struct PresentationQosPolicy {
    PresentationQosPolicyAccessScopeKind access_scope;
    boolean coherent_access;
    boolean ordered_access;
};
struct DeadlineQosPolicy {
    hmw_duration_t period;
};
struct LatencyBudgetQosPolicy {
    hmw_duration_t duration;
};
typedef enum OwnershipQosPolicyKind {
    SHARED_OWNERSHIP_QOS,
    EXCLUSIVE_OWNERSHIP_QOS
} OwnershipQosPolicyKind;
struct OwnershipQosPolicy {
    OwnershipQosPolicyKind kind;
};
struct OwnershipStrengthQosPolicy {
    long value;
};
typedef enum LivelinessQosPolicyKind {
    AUTOMATIC_LIVELINESS_QOS,
    MANUAL_BY_PARTICIPANT_LIVELINESS_QOS,
    MANUAL_BY_TOPIC_LIVELINESS_QOS
} LivelinessQosPolicyKind;
struct LivelinessQosPolicy {
    LivelinessQosPolicyKind kind;
    hmw_duration_t lease_duration;
};
struct TimeBasedFilterQosPolicy {
    hmw_duration_t minimum_separation;
};
struct PartitionQosPolicy {
    STRING name;
};

typedef enum ReliabilityQosPolicyKind {
    BEST_EFFORT_RELIABILITY_QOS,
    RELIABLE_RELIABILITY_QOS
} ReliabilityQosPolicyKind;

struct ReliabilityQosPolicy {
    ReliabilityQosPolicyKind kind;
    hmw_duration_t max_blocking_time;
};
typedef enum DestinationOrderQosPolicyKind {
    BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS,
    BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS
} DestinationOrderQosPolicyKind;
struct DestinationOrderQosPolicy {
    DestinationOrderQosPolicyKind kind;
};
typedef enum HistoryQosPolicyKind {
    KEEP_LAST_HISTORY_QOS,
    KEEP_ALL_HISTORY_QOS
} HistoryQosPolicyKind;
struct HistoryQosPolicy {
    HistoryQosPolicyKind kind;
    long depth;
};
struct ResourceLimitsQosPolicy {
    long max_samples;
    long max_instances;
    long max_samples_per_instance;
};
struct EntityFactoryQosPolicy {
    boolean autoenable_created_entities;
};
struct WriterDataLifecycleQosPolicy {
    boolean autodispose_unregistered_instances;
};
struct ReaderDataLifecycleQosPolicy {
    hmw_duration_t autopurge_nowriter_samples_delay;
    hmw_duration_t autopurge_disposed_samples_delay;
};
struct DurabilityServiceQosPolicy {
    hmw_duration_t service_cleanup_delay;
    HistoryQosPolicyKind history_kind;
    long history_depth;
    long max_samples;
    long max_instances;
    long max_samples_per_instance;
};

typedef struct DomainParticipantFactoryQos_t
{
    struct EntityFactoryQosPolicy entity_factory;
} DomainParticipantFactoryQos_t;
typedef struct DomainParticipantQos_t
{
    struct UserDataQosPolicy user_data;
    struct EntityFactoryQosPolicy entity_factory;
} DomainParticipantQos_t;
typedef struct TopicQos_t
{
    struct TopicDataQosPolicy topic_data;
    struct DurabilityQosPolicy durability;
    struct DurabilityServiceQosPolicy durability_service;
    struct DeadlineQosPolicy deadline;
    struct LatencyBudgetQosPolicy latency_budget;
    struct LivelinessQosPolicy liveliness;
    struct ReliabilityQosPolicy reliability;
    struct DestinationOrderQosPolicy destination_order;
    struct HistoryQosPolicy history;
    struct ResourceLimitsQosPolicy resource_limits;
    struct TransportPriorityQosPolicy transport_priority;
    struct LifespanQosPolicy lifespan;
    struct OwnershipQosPolicy ownership;
} TopicQos_t;
typedef struct DataWriterQos_t
{
    struct DurabilityQosPolicy durability;
    struct DurabilityServiceQosPolicy durability_service;
    struct DeadlineQosPolicy deadline;
    struct LatencyBudgetQosPolicy latency_budget;
    struct LivelinessQosPolicy liveliness;
    struct ReliabilityQosPolicy reliability;
    struct DestinationOrderQosPolicy destination_order;
    struct HistoryQosPolicy history;
    struct ResourceLimitsQosPolicy resource_limits;
    struct TransportPriorityQosPolicy transport_priority;
    struct LifespanQosPolicy lifespan;
    struct UserDataQosPolicy user_data;
    struct OwnershipQosPolicy ownership;
    struct OwnershipStrengthQosPolicy ownership_strength;
    struct WriterDataLifecycleQosPolicy writer_data_lifecycle;
} DataWriterQos_t;
typedef struct PublisherQos_t
{
    struct PresentationQosPolicy presentation;
    struct PartitionQosPolicy partition;
    struct GroupDataQosPolicy group_data;
    struct EntityFactoryQosPolicy entity_factory;
} PublisherQos_t;
typedef struct DataReaderQos_t
{
    struct DurabilityQosPolicy durability;
    struct DeadlineQosPolicy deadline;
    struct LatencyBudgetQosPolicy latency_budget;
    struct LivelinessQosPolicy liveliness;
    struct ReliabilityQosPolicy reliability;
    struct DestinationOrderQosPolicy destination_order;
    struct HistoryQosPolicy history;
    struct ResourceLimitsQosPolicy resource_limits;
    struct UserDataQosPolicy user_data;
    struct OwnershipQosPolicy ownership;
    struct TimeBasedFilterQosPolicy time_based_filter;
    struct ReaderDataLifecycleQosPolicy reader_data_lifecycle;
} DataReaderQos_t;
typedef struct SubscriberQos_t
{
    struct PresentationQosPolicy presentation;
    struct PartitionQosPolicy partition;
    struct GroupDataQosPolicy group_data;
    struct EntityFactoryQosPolicy entity_factory;
} SubscriberQos_t;

#ifdef __cplusplus
}
#endif

#endif // __HMW_QOS_POLICIES__