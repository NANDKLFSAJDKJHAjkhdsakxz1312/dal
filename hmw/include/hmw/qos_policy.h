#ifndef __HMW_QOS_POLICIES__
#define __HMW_QOS_POLICIES__

#include "base_type.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define HMW_LENGTH_UNLIMITED (-1)
static const long HMW_INFINITE_SECONDS = 0x7fffffff;
static const unsigned long HMW_INFINITE_NANOSECONDS = 0xffffffff;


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

typedef struct UserDataQosPolicy {
    SEQUENCE(octet) value;
} UserDataQosPolicy;

typedef struct TopicDataQosPolicy {
    SEQUENCE(octet) value;
} TopicDataQosPolicy;

typedef struct GroupDataQosPolicy {
    SEQUENCE(octet) value;
} GroupDataQosPolicy;

typedef struct TransportPriorityQosPolicy {
    long value;
} TransportPriorityQosPolicy;

typedef struct LifespanQosPolicy {
    hmw_duration_t duration;
} LifespanQosPolicy;

typedef enum DurabilityQosPolicyKind {
    VOLATILE_DURABILITY_QOS,
    TRANSIENT_LOCAL_DURABILITY_QOS,
    TRANSIENT_DURABILITY_QOS,
    PERSISTENT_DURABILITY_QOS
} DurabilityQosPolicyKind;

typedef struct DurabilityQosPolicy {
    DurabilityQosPolicyKind kind;
} DurabilityQosPolicy;

typedef enum PresentationQosPolicyAccessScopeKind {
    INSTANCE_PRESENTATION_QOS,
    TOPIC_PRESENTATION_QOS,
    GROUP_PRESENTATION_QOS
} PresentationQosPolicyAccessScopeKind;

typedef struct PresentationQosPolicy {
    PresentationQosPolicyAccessScopeKind access_scope;
    BOOLEAN coherent_access;
    BOOLEAN ordered_access;
} PresentationQosPolicy;

typedef struct DeadlineQosPolicy {
    hmw_duration_t period;
} DeadlineQosPolicy;

typedef struct LatencyBudgetQosPolicy {
    hmw_duration_t duration;
} LatencyBudgetQosPolicy;

typedef enum OwnershipQosPolicyKind {
    SHARED_OWNERSHIP_QOS,
    EXCLUSIVE_OWNERSHIP_QOS
} OwnershipQosPolicyKind;

typedef struct OwnershipQosPolicy {
    OwnershipQosPolicyKind kind;
} OwnershipQosPolicy;

typedef struct OwnershipStrengthQosPolicy {
    long value;
} OwnershipStrengthQosPolicy;

typedef enum LivelinessQosPolicyKind {
    AUTOMATIC_LIVELINESS_QOS,
    MANUAL_BY_PARTICIPANT_LIVELINESS_QOS,
    MANUAL_BY_TOPIC_LIVELINESS_QOS
} LivelinessQosPolicyKind;

typedef struct LivelinessQosPolicy {
    LivelinessQosPolicyKind kind;
    hmw_duration_t lease_duration;
} LivelinessQosPolicy;

typedef struct TimeBasedFilterQosPolicy {
    hmw_duration_t minimum_separation;
} TimeBasedFilterQosPolicy;

typedef struct PartitionQosPolicy {
    STRINGSeq name;
} PartitionQosPolicy;

typedef enum ReliabilityQosPolicyKind {
    BEST_EFFORT_RELIABILITY_QOS,
    RELIABLE_RELIABILITY_QOS
} ReliabilityQosPolicyKind;

typedef struct ReliabilityQosPolicy {
    ReliabilityQosPolicyKind kind;
    hmw_duration_t max_blocking_time;
} ReliabilityQosPolicy;

typedef enum DestinationOrderQosPolicyKind {
    BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS,
    BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS
} DestinationOrderQosPolicyKind;

typedef struct DestinationOrderQosPolicy {
    DestinationOrderQosPolicyKind kind;
} DestinationOrderQosPolicy;

typedef enum HistoryQosPolicyKind {
    KEEP_LAST_HISTORY_QOS,
    KEEP_ALL_HISTORY_QOS
} HistoryQosPolicyKind;

typedef struct HistoryQosPolicy {
    HistoryQosPolicyKind kind;
    long depth;
} HistoryQosPolicy;

typedef struct ResourceLimitsQosPolicy {
    long max_samples;
    long max_instances;
    long max_samples_per_instance;
} ResourceLimitsQosPolicy;

typedef struct EntityFactoryQosPolicy {
    BOOLEAN autoenable_created_entities;
} EntityFactoryQosPolicy;

typedef struct WriterDataLifecycleQosPolicy {
    BOOLEAN autodispose_unregistered_instances;
} WriterDataLifecycleQosPolicy;

typedef struct ReaderDataLifecycleQosPolicy {
    hmw_duration_t autopurge_nowriter_samples_delay;
    hmw_duration_t autopurge_disposed_samples_delay;
} ReaderDataLifecycleQosPolicy;

typedef struct DurabilityServiceQosPolicy {
    hmw_duration_t service_cleanup_delay;
    HistoryQosPolicyKind history_kind;
    long history_depth;
    long max_samples;
    long max_instances;
    long max_samples_per_instance;
} DurabilityServiceQosPolicy;

typedef struct DomainParticipantFactoryQos_t
{
    EntityFactoryQosPolicy entity_factory;
} DomainParticipantFactoryQos_t;

typedef struct hmw_domain_participant_qos_t
{
    UserDataQosPolicy user_data;
    EntityFactoryQosPolicy entity_factory;
} hmw_domain_participant_qos_t;

typedef struct hmw_topic_qos_t
{
    TopicDataQosPolicy topic_data;
    DurabilityQosPolicy durability;
    DurabilityServiceQosPolicy durability_service;
    DeadlineQosPolicy deadline;
    LatencyBudgetQosPolicy latency_budget;
    LivelinessQosPolicy liveliness;
    ReliabilityQosPolicy reliability;
    DestinationOrderQosPolicy destination_order;
    HistoryQosPolicy history;
    ResourceLimitsQosPolicy resource_limits;
    TransportPriorityQosPolicy transport_priority;
    LifespanQosPolicy lifespan;
    OwnershipQosPolicy ownership;
} hmw_topic_qos_t;

typedef struct hmw_datawriter_qos_t
{
    DurabilityQosPolicy durability;
    DurabilityServiceQosPolicy durability_service;
    DeadlineQosPolicy deadline;
    LatencyBudgetQosPolicy latency_budget;
    LivelinessQosPolicy liveliness;
    ReliabilityQosPolicy reliability;
    DestinationOrderQosPolicy destination_order;
    HistoryQosPolicy history;
    ResourceLimitsQosPolicy resource_limits;
    TransportPriorityQosPolicy transport_priority;
    LifespanQosPolicy lifespan;
    UserDataQosPolicy user_data;
    OwnershipQosPolicy ownership;
    OwnershipStrengthQosPolicy ownership_strength;
    WriterDataLifecycleQosPolicy writer_data_lifecycle;
} hmw_datawriter_qos_t;

typedef struct hmw_publisher_qos_t
{
    PresentationQosPolicy presentation;
    PartitionQosPolicy partition;
    GroupDataQosPolicy group_data;
    EntityFactoryQosPolicy entity_factory;
} hmw_publisher_qos_t;

typedef struct hmw_datareader_qos_t
{
    DurabilityQosPolicy durability;
    DeadlineQosPolicy deadline;
    LatencyBudgetQosPolicy latency_budget;
    LivelinessQosPolicy liveliness;
    ReliabilityQosPolicy reliability;
    DestinationOrderQosPolicy destination_order;
    HistoryQosPolicy history;
    ResourceLimitsQosPolicy resource_limits;
    UserDataQosPolicy user_data;
    OwnershipQosPolicy ownership;
    TimeBasedFilterQosPolicy time_based_filter;
    ReaderDataLifecycleQosPolicy reader_data_lifecycle;
} hmw_datareader_qos_t;

typedef struct hmw_subscriber_qos_t
{
    PresentationQosPolicy presentation;
    PartitionQosPolicy partition;
    GroupDataQosPolicy group_data;
    EntityFactoryQosPolicy entity_factory;
} hmw_subscriber_qos_t;


hmw_domain_participant_qos_t * create_default_participant_qos();
void delete_participant_qos(hmw_domain_participant_qos_t * qos);

hmw_topic_qos_t * create_default_topic_qos();
void delete_topic_qos(hmw_topic_qos_t * qos);

hmw_publisher_qos_t * create_default_publisher_qos();
void delete_publisher_qos(hmw_publisher_qos_t * qos);

hmw_subscriber_qos_t * create_default_subscriber_qos();
void delete_subscriber_qos(hmw_subscriber_qos_t * qos);

hmw_datawriter_qos_t * create_default_datawriter_qos();
void delete_datawriter_qos(hmw_datawriter_qos_t * qos);

hmw_datareader_qos_t * create_default_datareader_qos();
void delete_datareader_qos(hmw_datareader_qos_t * qos);

#define HMW_PARTICIPANT_QOS_DEFAULT (hmw_domain_participant_qos_t *)NULL
#define HMW_TOPIC_QOS_DEFAULT (hmw_topic_qos_t *)NULL
#define HMW_PUBLISHER_QOS_DEFAULT (hmw_publisher_qos_t *)NULL
#define HMW_SUBSCRIBER_QOS_DEFAULT (hmw_subscriber_qos_t *)NULL
#define HMW_DATAWRITER_QOS_DEFAULT (hmw_datawriter_qos_t *)NULL
#define HMW_DATAREADER_QOS_DEFAULT (hmw_datareader_qos_t *)NULL


#ifdef __cplusplus
}
#endif

#endif // __HMW_QOS_POLICIES__