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

#include "hmw/allocator.h"
#include "hmw/qos_policy.h"

static const hmw_duration_t duration_zero = {0, 0};
static const hmw_duration_t duration_100ms = {0, 100000000};
static const hmw_duration_t duration_infinite = {HMW_INFINITE_SECONDS,
                                                 HMW_INFINITE_NANOSECONDS};

hmw_domain_participant_qos_t* create_default_participant_qos()
{
    hmw_domain_participant_qos_t* qos = hmw_domain_participant_qos_allocate();
    INIT_SEQUENCE(octet, &qos->user_data.value);
    qos->entity_factory.autoenable_created_entities = TRUE;
    qos->localhost_only = FALSE;
    INIT_SEQUENCE_WITH_CAPACITY(hmw_locator_t, &qos->multicast_locator_seq, 5);
    INIT_SEQUENCE_WITH_CAPACITY(hmw_locator_t, &qos->unicast_locator_seq, 5);

    return qos;
}

void delete_participant_qos(hmw_domain_participant_qos_t* qos)
{
    if (NULL == qos)
        return;
    DEEP_CLEAR_SEQUENCE(octet, &qos->user_data.value);
    DEEP_CLEAR_SEQUENCE(hmw_locator_t, &qos->multicast_locator_seq);
    DEEP_CLEAR_SEQUENCE(hmw_locator_t, &qos->unicast_locator_seq);
    hmw_domain_participant_qos_free(qos);
}

hmw_topic_qos_t* create_default_topic_qos()
{
    hmw_topic_qos_t* qos = hmw_topic_qos_allocate();
    INIT_SEQUENCE(octet, &(qos->topic_data.value));
    qos->durability.kind = HMW_VOLATILE_DURABILITY_QOS;

    qos->durability_service.service_cleanup_delay = duration_zero;
    qos->durability_service.history_kind = HMW_KEEP_LAST_HISTORY_QOS;
    qos->durability_service.history_depth = 1;
    qos->durability_service.max_samples = HMW_LENGTH_UNLIMITED;
    qos->durability_service.max_instances = HMW_LENGTH_UNLIMITED;
    qos->durability_service.max_samples_per_instance = HMW_LENGTH_UNLIMITED;

    qos->deadline.period = duration_infinite;
    qos->latency_budget.duration = duration_zero;

    qos->liveliness.kind = HMW_AUTOMATIC_LIVELINESS_QOS;
    qos->liveliness.lease_duration = duration_infinite;

    qos->reliability.kind = HMW_BEST_EFFORT_RELIABILITY_QOS;
    qos->reliability.max_blocking_time = duration_100ms;
    qos->destination_order.kind =
        HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;

    qos->history.kind = HMW_KEEP_LAST_HISTORY_QOS;
    qos->history.depth = 1;

    qos->resource_limits.max_samples = 5000;
    qos->resource_limits.max_instances = 10;
    qos->resource_limits.max_samples_per_instance = 400;

    qos->transport_priority.value = 0;
    qos->lifespan.duration = duration_infinite;
    qos->ownership.kind = HMW_SHARED_OWNERSHIP_QOS;

    return qos;
}

void delete_topic_qos(hmw_topic_qos_t* qos)
{
    if (NULL == qos)
        return;
    CLEAR_SEQUENCE(octet, &(qos->topic_data.value));
    hmw_topic_qos_free(qos);
}

hmw_publisher_qos_t* create_default_publisher_qos()
{
    hmw_publisher_qos_t* qos = hmw_publisher_qos_allocate();
    qos->presentation.access_scope = HMW_INSTANCE_PRESENTATION_QOS;
    qos->presentation.coherent_access = FALSE;
    qos->presentation.ordered_access = FALSE;

    string_seq_init(&(qos->partition.name), DEFAULT_STR_SEQ_CAPACITY);
    INIT_SEQUENCE(octet, &(qos->group_data.value));

    qos->entity_factory.autoenable_created_entities = TRUE;

    return qos;
}

void delete_publisher_qos(hmw_publisher_qos_t* qos)
{
    if (NULL == qos)
        return;
    CLEAR_SEQUENCE(octet, &(qos->group_data.value));
    hmw_publisher_qos_free(qos);
}

hmw_subscriber_qos_t* create_default_subscriber_qos()
{
    hmw_subscriber_qos_t* qos = hmw_subscriber_qos_allocate();
    qos->presentation.access_scope = HMW_INSTANCE_PRESENTATION_QOS;
    qos->presentation.coherent_access = FALSE;
    qos->presentation.ordered_access = FALSE;

    string_seq_init(&(qos->partition.name), DEFAULT_STR_SEQ_CAPACITY);
    INIT_SEQUENCE(octet, &(qos->group_data.value));

    qos->entity_factory.autoenable_created_entities = TRUE;

    return qos;
}

void delete_subscriber_qos(hmw_subscriber_qos_t* qos)
{
    if (NULL == qos)
        return;
    CLEAR_SEQUENCE(octet, &(qos->group_data.value));
    hmw_subscriber_qos_free(qos);
}

hmw_datawriter_qos_t* create_default_datawriter_qos()
{
    hmw_datawriter_qos_t* qos = hmw_datawriter_qos_allocate();
    qos->durability.kind = HMW_TRANSIENT_LOCAL_DURABILITY_QOS;

    qos->durability_service.service_cleanup_delay = duration_zero;
    qos->durability_service.history_kind = HMW_KEEP_LAST_HISTORY_QOS;
    qos->durability_service.history_depth = 1;
    qos->durability_service.max_samples = HMW_LENGTH_UNLIMITED;
    qos->durability_service.max_instances = HMW_LENGTH_UNLIMITED;
    qos->durability_service.max_samples_per_instance = HMW_LENGTH_UNLIMITED;

    qos->deadline.period = duration_infinite;
    qos->latency_budget.duration = duration_zero;

    qos->liveliness.kind = HMW_AUTOMATIC_LIVELINESS_QOS;
    qos->liveliness.lease_duration = duration_infinite;

    qos->reliability.kind = HMW_RELIABLE_RELIABILITY_QOS;
    qos->reliability.max_blocking_time = duration_100ms;

    qos->destination_order.kind =
        HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;

    qos->history.kind = HMW_KEEP_LAST_HISTORY_QOS;
    qos->history.depth = 1;

    qos->resource_limits.max_samples = 5000;
    qos->resource_limits.max_instances = 10;
    qos->resource_limits.max_samples_per_instance = 400;

    qos->transport_priority.value = 0;

    qos->lifespan.duration = duration_infinite;

    INIT_SEQUENCE(octet, &(qos->user_data.value));

    qos->ownership.kind = HMW_SHARED_OWNERSHIP_QOS;

    qos->ownership_strength.value = 0;

    qos->writer_data_lifecycle.autodispose_unregistered_instances = TRUE;

    return qos;
}

void delete_datawriter_qos(hmw_datawriter_qos_t* qos)
{
    if (NULL == qos)
        return;
    CLEAR_SEQUENCE(octet, &(qos->user_data.value));
    hmw_datawriter_qos_free(qos);
}

hmw_datareader_qos_t* create_default_datareader_qos()
{
    hmw_datareader_qos_t* qos = hmw_datareader_qos_allocate();
    qos->durability.kind = HMW_VOLATILE_DURABILITY_QOS;
    qos->deadline.period = duration_infinite;
    qos->latency_budget.duration = duration_zero;

    qos->liveliness.kind = HMW_AUTOMATIC_LIVELINESS_QOS;
    qos->liveliness.lease_duration = duration_infinite;

    qos->reliability.kind = HMW_BEST_EFFORT_RELIABILITY_QOS;
    qos->reliability.max_blocking_time = duration_100ms;

    qos->destination_order.kind =
        HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;

    qos->history.kind = HMW_KEEP_LAST_HISTORY_QOS;
    qos->history.depth = 1;

    qos->resource_limits.max_samples = 5000;
    qos->resource_limits.max_instances = 10;
    qos->resource_limits.max_samples_per_instance = 400;

    INIT_SEQUENCE(octet, &(qos->user_data.value));

    qos->ownership.kind = HMW_SHARED_OWNERSHIP_QOS;

    qos->time_based_filter.minimum_separation = duration_zero;

    qos->reader_data_lifecycle.autopurge_nowriter_samples_delay =
        duration_infinite;
    qos->reader_data_lifecycle.autopurge_disposed_samples_delay =
        duration_infinite;
    return qos;
}

void delete_datareader_qos(hmw_datareader_qos_t* qos)
{
    if (NULL == qos)
        return;
    CLEAR_SEQUENCE(octet, &(qos->user_data.value));
    hmw_datareader_qos_free(qos);
}
