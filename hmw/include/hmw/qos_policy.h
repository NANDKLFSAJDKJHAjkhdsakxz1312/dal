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

#ifndef _HMW_QOS_POLICIES_
#define _HMW_QOS_POLICIES_

#include "base_type.h"
#include "locator.h"
#include "hmw/string_sequence.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HMW_LENGTH_UNLIMITED (-1)
static const long HMW_INFINITE_SECONDS = 0x7fffffff;
static const unsigned long HMW_INFINITE_NANOSECONDS = 0xffffffff;

enum hmw_qos_policy_e
{
    HMW_INVALID_QOS_POLICY_ID = 0,  //< Does not refer to any valid QosPolicy

    // Standard QosPolicies
    HMW_USERDATA_QOS_POLICY_ID = 1,              //< UserDataQosPolicy
    HMW_DURABILITY_QOS_POLICY_ID = 2,            //< DurabilityQosPolicy
    HMW_PRESENTATION_QOS_POLICY_ID = 3,          //< PresentationQosPolicy
    HMW_DEADLINE_QOS_POLICY_ID = 4,              //< DeadlineQosPolicy
    HMW_LATENCYBUDGET_QOS_POLICY_ID = 5,         //< LatencyBudgetQosPolicy
    HMW_OWNERSHIP_QOS_POLICY_ID = 6,             //< OwnershipQosPolicy
    HMW_OWNERSHIPSTRENGTH_QOS_POLICY_ID = 7,     //< OwnershipStrengthQosPolicy
    HMW_LIVELINESS_QOS_POLICY_ID = 8,            //< LivelinessQosPolicy
    HMW_TIMEBASEDFILTER_QOS_POLICY_ID = 9,       //< TimeBasedFilterQosPolicy
    HMW_PARTITION_QOS_POLICY_ID = 10,            //< PartitionQosPolicy
    HMW_RELIABILITY_QOS_POLICY_ID = 11,          //< ReliabilityQosPolicy
    HMW_DESTINATIONORDER_QOS_POLICY_ID = 12,     //< DestinationOrderQosPolicy
    HMW_HISTORY_QOS_POLICY_ID = 13,              //< HistoryQosPolicy
    HMW_RESOURCELIMITS_QOS_POLICY_ID = 14,       //< ResourceLimitsQosPolicy
    HMW_ENTITYFACTORY_QOS_POLICY_ID = 15,        //< EntityFactoryQosPolicy
    HMW_WRITERDATALIFECYCLE_QOS_POLICY_ID = 16,  //< WriterDataLifecycleQosPolicy
    HMW_READERDATALIFECYCLE_QOS_POLICY_ID = 17,  //< ReaderDataLifecycleQosPolicy
    HMW_TOPICDATA_QOS_POLICY_ID = 18,            //< TopicDataQosPolicy
    HMW_GROUPDATA_QOS_POLICY_ID = 19,            //< GroupDataQosPolicy
    HMW_TRANSPORTPRIORITY_QOS_POLICY_ID = 20,    //< TransportPriorityQosPolicy
    HMW_LIFESPAN_QOS_POLICY_ID = 21,             //< LifespanQosPolicy
    HMW_DURABILITYSERVICE_QOS_POLICY_ID = 22,    //< DurabilityServiceQosPolicy
};

typedef struct hmw_user_data_qos_policy_t
{
    SEQUENCE(octet) value;
} hmw_user_data_qos_policy_t;

typedef struct hmw_topic_data_qos_policy_t
{
    SEQUENCE(octet) value;
} hmw_topic_data_qos_policy_t;

typedef struct hmw_group_data_qos_policy_t
{
    SEQUENCE(octet) value;
} hmw_group_data_qos_policy_t;

typedef struct hmw_transport_priority_qos_policy_t
{
    long value;
} hmw_transport_priority_qos_policy_t;

typedef struct hmw_lifespan_qos_policy_t
{
    hmw_duration_t duration;
} hmw_lifespan_qos_policy_t;

typedef enum hmw_durability_qos_policy_kind_e
{
    HMW_VOLATILE_DURABILITY_QOS,
    HMW_TRANSIENT_LOCAL_DURABILITY_QOS,
    HMW_TRANSIENT_DURABILITY_QOS,
    HMW_PERSISTENT_DURABILITY_QOS
} hmw_durability_qos_policy_kind_e;

typedef struct hmw_durability_qos_policy_t
{
    hmw_durability_qos_policy_kind_e kind;
} hmw_durability_qos_policy_t;

typedef enum hmw_presentation_qos_policy_access_scope_kind_e
{
    HMW_INSTANCE_PRESENTATION_QOS,
    HMW_TOPIC_PRESENTATION_QOS,
    HMW_GROUP_PRESENTATION_QOS
} hmw_presentation_qos_policy_access_scope_kind_e;

typedef struct hmw_presentation_qos_policy_t
{
    hmw_presentation_qos_policy_access_scope_kind_e access_scope;
    BOOLEAN coherent_access;
    BOOLEAN ordered_access;
} hmw_presentation_qos_policy_t;

typedef struct hmw_deadline_qos_policy_t
{
    hmw_duration_t period;
} hmw_deadline_qos_policy_t;

typedef struct hmw_latency_budget_qos_policy_t
{
    hmw_duration_t duration;
} hmw_latency_budget_qos_policy_t;

typedef enum hmw_ownership_qos_policy_e
{
    HMW_SHARED_OWNERSHIP_QOS,
    HMW_EXCLUSIVE_OWNERSHIP_QOS
} hmw_ownership_qos_policy_e;

typedef struct hmw_ownership_qos_policy_t
{
    hmw_ownership_qos_policy_e kind;
} hmw_ownership_qos_policy_t;

typedef struct hmw_ownership_strength_qos_policy_t
{
    long value;
} hmw_ownership_strength_qos_policy_t;

typedef enum hmw_liveliness_qos_policy_kind_e
{
    HMW_AUTOMATIC_LIVELINESS_QOS,
    HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS,
    HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS
} hmw_liveliness_qos_policy_kind_e;

typedef struct hmw_liveliness_qos_policy_t
{
    hmw_liveliness_qos_policy_kind_e kind;
    hmw_duration_t lease_duration;
} hmw_liveliness_qos_policy_t;

typedef struct hmw_time_based_filter_qos_policy_t
{
    hmw_duration_t minimum_separation;
} hmw_time_based_filter_qos_policy_t;

typedef struct hmw_partition_qos_policy_t
{
    hmw_stringseq_t name;
} hmw_partition_qos_policy_t;

typedef enum hmw_reliability_qos_policy_kind_e
{
    HMW_BEST_EFFORT_RELIABILITY_QOS,
    HMW_RELIABLE_RELIABILITY_QOS
} hmw_reliability_qos_policy_kind_e;

typedef struct hmw_reliability_qos_policy_t
{
    hmw_reliability_qos_policy_kind_e kind;
    hmw_duration_t max_blocking_time;
} hmw_reliability_qos_policy_t;

typedef enum hmw_destination_order_qos_policy_kind_e
{
    HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS,
    HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS
} hmw_destination_order_qos_policy_kind_e;

typedef struct hmw_destination_order_qos_policy_t
{
    hmw_destination_order_qos_policy_kind_e kind;
} hmw_destination_order_qos_policy_t;

typedef enum hmw_history_qos_policy_kind_e
{
    HMW_KEEP_LAST_HISTORY_QOS,
    HMW_KEEP_ALL_HISTORY_QOS
} hmw_history_qos_policy_kind_e;

typedef struct hmw_history_qos_policy_t
{
    hmw_history_qos_policy_kind_e kind;
    long depth;
} hmw_history_qos_policy_t;

typedef struct hmw_resource_limits_qos_policy_t
{
    long max_samples;
    long max_instances;
    long max_samples_per_instance;
} hmw_resource_limits_qos_policy_t;

typedef struct hmw_entity_factory_qos_policy_t
{
    BOOLEAN autoenable_created_entities;
} hmw_entity_factory_qos_policy_t;

typedef struct hmw_writer_data_lifecycle_qos_policy_t
{
    BOOLEAN autodispose_unregistered_instances;
} hmw_writer_data_lifecycle_qos_policy_t;

typedef struct hmw_reader_data_lifecycle_qos_policy_t
{
    hmw_duration_t autopurge_nowriter_samples_delay;
    hmw_duration_t autopurge_disposed_samples_delay;
} hmw_reader_data_lifecycle_qos_policy_t;

typedef struct hmw_durability_service_qos_policy_t
{
    hmw_duration_t service_cleanup_delay;
    hmw_history_qos_policy_kind_e history_kind;
    long history_depth;
    long max_samples;
    long max_instances;
    long max_samples_per_instance;
} hmw_durability_service_qos_policy_t;

typedef struct hmw_domain_participant_factory_qos_t
{
    hmw_entity_factory_qos_policy_t entity_factory;
} hmw_domain_participant_factory_qos_t;

typedef struct hmw_domain_participant_qos_t
{
    // DDS spec.
    hmw_user_data_qos_policy_t user_data;
    hmw_entity_factory_qos_policy_t entity_factory;
    // extra
    const char* participant_name;
    BOOLEAN localhost_only;
    SEQUENCE(hmw_locator_t) multicast_locator_seq;
    SEQUENCE(hmw_locator_t) unicast_locator_seq;
} hmw_domain_participant_qos_t;

typedef struct hmw_topic_qos_t
{
    hmw_topic_data_qos_policy_t topic_data;
    hmw_durability_qos_policy_t durability;
    hmw_durability_service_qos_policy_t durability_service;
    hmw_deadline_qos_policy_t deadline;
    hmw_latency_budget_qos_policy_t latency_budget;
    hmw_liveliness_qos_policy_t liveliness;
    hmw_reliability_qos_policy_t reliability;
    hmw_destination_order_qos_policy_t destination_order;
    hmw_history_qos_policy_t history;
    hmw_resource_limits_qos_policy_t resource_limits;
    hmw_transport_priority_qos_policy_t transport_priority;
    hmw_lifespan_qos_policy_t lifespan;
    hmw_ownership_qos_policy_t ownership;
} hmw_topic_qos_t;

typedef struct hmw_datawriter_qos_t
{
    hmw_durability_qos_policy_t durability;
    hmw_durability_service_qos_policy_t durability_service;
    hmw_deadline_qos_policy_t deadline;
    hmw_latency_budget_qos_policy_t latency_budget;
    hmw_liveliness_qos_policy_t liveliness;
    hmw_reliability_qos_policy_t reliability;
    hmw_destination_order_qos_policy_t destination_order;
    hmw_history_qos_policy_t history;
    hmw_resource_limits_qos_policy_t resource_limits;
    hmw_transport_priority_qos_policy_t transport_priority;
    hmw_lifespan_qos_policy_t lifespan;
    hmw_user_data_qos_policy_t user_data;
    hmw_ownership_qos_policy_t ownership;
    hmw_ownership_strength_qos_policy_t ownership_strength;
    hmw_writer_data_lifecycle_qos_policy_t writer_data_lifecycle;
} hmw_datawriter_qos_t;

typedef struct hmw_publisher_qos_t
{
    hmw_presentation_qos_policy_t presentation;
    hmw_partition_qos_policy_t partition;
    hmw_group_data_qos_policy_t group_data;
    hmw_entity_factory_qos_policy_t entity_factory;
} hmw_publisher_qos_t;

typedef struct hmw_datareader_qos_t
{
    hmw_durability_qos_policy_t durability;
    hmw_deadline_qos_policy_t deadline;
    hmw_latency_budget_qos_policy_t latency_budget;
    hmw_liveliness_qos_policy_t liveliness;
    hmw_reliability_qos_policy_t reliability;
    hmw_destination_order_qos_policy_t destination_order;
    hmw_history_qos_policy_t history;
    hmw_resource_limits_qos_policy_t resource_limits;
    hmw_user_data_qos_policy_t user_data;
    hmw_ownership_qos_policy_t ownership;
    hmw_time_based_filter_qos_policy_t time_based_filter;
    hmw_reader_data_lifecycle_qos_policy_t reader_data_lifecycle;
} hmw_datareader_qos_t;

typedef struct hmw_subscriber_qos_t
{
    hmw_presentation_qos_policy_t presentation;
    hmw_partition_qos_policy_t partition;
    hmw_group_data_qos_policy_t group_data;
    hmw_entity_factory_qos_policy_t entity_factory;
} hmw_subscriber_qos_t;

hmw_domain_participant_qos_t* create_default_participant_qos();
void delete_participant_qos(hmw_domain_participant_qos_t* qos);

hmw_topic_qos_t* create_default_topic_qos();
void delete_topic_qos(hmw_topic_qos_t* qos);

hmw_publisher_qos_t* create_default_publisher_qos();
void delete_publisher_qos(hmw_publisher_qos_t* qos);

hmw_subscriber_qos_t* create_default_subscriber_qos();
void delete_subscriber_qos(hmw_subscriber_qos_t* qos);

hmw_datawriter_qos_t* create_default_datawriter_qos();
void delete_datawriter_qos(hmw_datawriter_qos_t* qos);

hmw_datareader_qos_t* create_default_datareader_qos();
void delete_datareader_qos(hmw_datareader_qos_t* qos);

#define HMW_PARTICIPANT_QOS_DEFAULT (hmw_domain_participant_qos_t*)NULL
#define HMW_TOPIC_QOS_DEFAULT (hmw_topic_qos_t*)NULL
#define HMW_PUBLISHER_QOS_DEFAULT (hmw_publisher_qos_t*)NULL
#define HMW_SUBSCRIBER_QOS_DEFAULT (hmw_subscriber_qos_t*)NULL
#define HMW_DATAWRITER_QOS_DEFAULT (hmw_datawriter_qos_t*)NULL
#define HMW_DATAREADER_QOS_DEFAULT (hmw_datareader_qos_t*)NULL

#ifdef __cplusplus
}
#endif

#endif  // _HMW_QOS_POLICIES_