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

#include "hmw_greenstonedds/converter/QosConverter.hpp"

using namespace DDS;
using namespace dds::domain;
using namespace dds::sub;
using namespace dds::pub;
using namespace dds::topic;

QosConverter* QosConverter::singleton_ = nullptr;

QosConverter::QosConverter() {}

QosConverter* QosConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new QosConverter();
    }
    return singleton_;
}

hmw_ret_t QosConverter::SetMulticastLocatorsToGsddsParticipantQos(SEQUENCE_BASE* seq,
                                                                  GsParticipantQosPtr& g_qos)
{
    if (seq == nullptr || g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    Locator_t g_locator;
    uint32_t multicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);

    if (multicast_locator_num == 0) {
        std::string default_multicast_locator = "233.233.3.0";
        g_locator.setAddress((octet*)default_multicast_locator.c_str());
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficMulticastLocatorList.push_back(
            g_locator);
        return HMW_RETCODE_OK;
    }

    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    if (h_locator == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "calloc hmw_locator_t failed: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    for (int i = 0; i < multicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        g_locator.kind = LocatorKindConverter::GetInstance()->ConvertLocatorkindFromHmwToFastdds(
            (*h_locator).kind);

        std::string ip_str = std::string((const char*)(h_locator->address),
                                         GetStringLengthInByteArray(h_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION()
                << "multicast_locator invalid address: " << ip_str << LOG_ENDL;
            return HMW_RETCODE_BAD_PARAMETER;
        }
        g_locator.setAddress((octet*)ip_str.c_str());
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficMulticastLocatorList.push_back(
            g_locator);
    }
    free(h_locator);

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::SetUnicastLocatorsToGsddsParticipantQos(SEQUENCE_BASE* seq,
                                                                GsParticipantQosPtr& g_qos)
{
    if (seq == nullptr || g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    Locator_t g_locator;
    uint32_t unicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);

    if (unicast_locator_num == 0)
        return HMW_RETCODE_OK;

    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    for (int i = 0; i < unicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        g_locator.kind = LocatorKindConverter::GetInstance()->ConvertLocatorkindFromHmwToFastdds(
            h_locator->kind);

        auto ip_str = std::string((const char*)(h_locator->address),
                                  GetStringLengthInByteArray(h_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION() << "unicast_locator invalid address: " << ip_str << LOG_ENDL;
            return HMW_RETCODE_BAD_PARAMETER;
        }
        g_locator.setAddress((octet*)ip_str.c_str());
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficUnicastLocatorList.push_back(
            g_locator);
    }
    free(h_locator);

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertParticipantQosFromHmwToGsdds(hmw_domain_participant_qos_t* h_qos,
                                                            GsParticipantQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    if (h_qos == HMW_PARTICIPANT_QOS_DEFAULT) {
        ParticipantAttributes participant_arrt;
        participant_arrt.spdpAttributes.domainId = 0;
        participant_arrt.participantID = 0;
        g_qos->rtps_participant_attributes = participant_arrt;

        Locator_t g_locator;
        std::string def_multicast_locator = "233.233.3.0";
        g_locator.setAddress((octet*)def_multicast_locator.c_str());
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficMulticastLocatorList.push_back(
            g_locator);

        std::string def_unicast_locator = "127.0.0.1";
        g_locator.setAddress((octet*)def_unicast_locator.c_str());
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficUnicastLocatorList.push_back(
            g_locator);

        return HMW_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            vec.push_back(val);
            g_qos->user_data.value.push_back(val);
        }
    }
    g_qos->entity_factory.autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;
    g_qos->rtps_participant_attributes.spdpAttributes.domainId = 10;
    g_qos->rtps_participant_attributes.participantID = 10;
    SetMulticastLocatorsToGsddsParticipantQos(&h_qos->multicast_locator_seq, g_qos);
    SetUnicastLocatorsToGsddsParticipantQos(&h_qos->unicast_locator_seq, g_qos);
    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertPublisherQosFromHmwToGsdds(hmw_publisher_qos_t* h_qos,
                                                          GsPublisherQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_PUBLISHER_QOS_DEFAULT) {
        return HMW_RETCODE_OK;
    }

    switch (h_qos->presentation.access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            g_qos->presentation.access_scope = INSTANCE_PRESENTATION_QOS;
            break;
        case HMW_TOPIC_PRESENTATION_QOS:
            g_qos->presentation.access_scope = TOPIC_PRESENTATION_QOS;
            break;
        case HMW_GROUP_PRESENTATION_QOS:
            g_qos->presentation.access_scope = GROUP_PRESENTATION_QOS;
            break;
    }
    g_qos->presentation.coherent_access = h_qos->presentation.coherent_access;
    g_qos->presentation.ordered_access = h_qos->presentation.ordered_access;

    // TODO: hmw_partition_qos_policy_t

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->group_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->group_data.value, i, &val);
            g_qos->group_data.value.push_back(val);
        }
    }

    g_qos->entity_factory.autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertSubscriberQosFromHmwToGsdds(hmw_subscriber_qos_t* h_qos,
                                                           GsSubscriberQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_SUBSCRIBER_QOS_DEFAULT) {
        return HMW_RETCODE_OK;
    }

    switch (h_qos->presentation.access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            g_qos->presentation.access_scope = INSTANCE_PRESENTATION_QOS;
            break;
        case HMW_TOPIC_PRESENTATION_QOS:
            g_qos->presentation.access_scope = TOPIC_PRESENTATION_QOS;
            break;
        case HMW_GROUP_PRESENTATION_QOS:
            g_qos->presentation.access_scope = GROUP_PRESENTATION_QOS;
            break;
    }
    g_qos->presentation.coherent_access = h_qos->presentation.coherent_access;
    g_qos->presentation.ordered_access = h_qos->presentation.ordered_access;

    // TODO: hmw_partition_qos_policy_t

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->group_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->group_data.value, i, &val);
            g_qos->group_data.value.push_back(val);
        }
    }

    g_qos->entity_factory.autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    return HMW_RETCODE_OK;
}

inline uint32_t nansec2fraction(uint64_t nansec)
{
    return nansec * (1L << 32L) / 1000000000L;
}

hmw_ret_t QosConverter::ConvertTopicQosFromHmwToGsdds(hmw_topic_qos_t* h_qos, GsTopicQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_TOPIC_QOS_DEFAULT) {
        g_qos->topic_data.value.push_back('0');
        return HMW_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->topic_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->topic_data.value, i, &val);
            g_qos->topic_data.value.push_back(val);
        }
    }

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            g_qos->durability.kind = VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            g_qos->durability.kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    g_qos->durability_service.service_cleanup_delay.seconds =
        h_qos->durability_service.service_cleanup_delay.sec & 0x00000000FFFFFFFF;

    g_qos->durability_service.service_cleanup_delay.fraction =
        nansec2fraction(h_qos->durability_service.service_cleanup_delay.nanosec);

    switch (h_qos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            g_qos->durability_service.history_kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            g_qos->durability_service.history_kind = KEEP_ALL_HISTORY_QOS;
            break;
    }
    g_qos->durability_service.history_depth = h_qos->durability_service.history_depth;
    g_qos->durability_service.max_samples = h_qos->durability_service.max_samples;
    g_qos->durability_service.max_instances = h_qos->durability_service.max_instances;
    g_qos->durability_service.max_samples_per_instance =
        h_qos->durability_service.max_samples_per_instance;

    g_qos->deadline.period.seconds = h_qos->deadline.period.sec;
    g_qos->deadline.period.fraction = nansec2fraction(h_qos->deadline.period.nanosec);

    g_qos->latency_budget.duration.seconds = h_qos->latency_budget.duration.sec;
    g_qos->latency_budget.duration.fraction =
        nansec2fraction(h_qos->latency_budget.duration.nanosec);

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    g_qos->liveliness.lease_duration.seconds = h_qos->liveliness.lease_duration.sec;
    g_qos->liveliness.lease_duration.fraction =
        nansec2fraction(h_qos->liveliness.lease_duration.nanosec);

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            g_qos->reliability.kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            g_qos->reliability.kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    g_qos->reliability.max_blocking_time.seconds = h_qos->reliability.max_blocking_time.sec;
    g_qos->reliability.max_blocking_time.fraction =
        nansec2fraction(h_qos->reliability.max_blocking_time.nanosec);

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    g_qos->history.depth = h_qos->history.depth;

    g_qos->resource_limits.max_samples = h_qos->resource_limits.max_samples;
    g_qos->resource_limits.max_instances = h_qos->resource_limits.max_instances;
    g_qos->resource_limits.max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    g_qos->transport_priority.value = h_qos->transport_priority.value;

    g_qos->lifespan.duration.seconds = h_qos->lifespan.duration.sec;
    g_qos->lifespan.duration.fraction = nansec2fraction(h_qos->lifespan.duration.nanosec);

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            g_qos->ownership.kind = SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            g_qos->ownership.kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataWriterQosFromHmwToGsdds(hmw_datawriter_qos_t* h_qos,
                                                           GsWriterQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_DATAWRITER_QOS_DEFAULT) {
        g_qos->resource_limits.max_samples = 50;
        g_qos->resource_limits.max_instances = 1;
        g_qos->resource_limits.max_samples_per_instance = 50;
        g_qos->durability.kind = DurabilityQosPolicyKind::VOLATILE_DURABILITY_QOS;
        g_qos->history.kind = HistoryQosPolicyKind::KEEP_ALL_HISTORY_QOS;
        g_qos->history.depth = 1;
        g_qos->reliability.kind = ReliabilityQosPolicyKind::RELIABLE_RELIABILITY_QOS;
        g_qos->reliability.max_blocking_time = Duration_t(100);
        g_qos->ownership.kind = OwnershipQosPolicyKind::SHARED_OWNERSHIP_QOS;
        g_qos->ownership_strength.value = 20;
        g_qos->liveliness.kind = LivelinessQosPolicyKind::AUTOMATIC_LIVELINESS_QOS;
        DataWriterAttributes datawriter_attr;
        datawriter_attr.isStateful = true;
        datawriter_attr.pushMode = true;
        datawriter_attr.isSync = false;
        datawriter_attr.commKind = 1;
        datawriter_attr.isAutoOp = true;
        datawriter_attr.heartbeatPeriod = 4;
        datawriter_attr.nackResponseDelay = 1;
        datawriter_attr.nackSupperRessionDuration = 1;
        datawriter_attr.historyCacheCapacity = 100;
        datawriter_attr.maxFragSize = 65500;
        datawriter_attr.dataChannelFlowCtlBandWidth = 0;
        datawriter_attr.hbWithDataPerSeqNum = 10;
        datawriter_attr.batchSize = 10;
        datawriter_attr.enableZeroCopy = false;
        datawriter_attr.zeroCopyMemorySize = 104857600;
        return HMW_RETCODE_OK;
    }

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            g_qos->durability.kind = VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            g_qos->durability.kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    g_qos->durability_service.service_cleanup_delay.seconds =
        h_qos->durability_service.service_cleanup_delay.sec;
    g_qos->durability_service.service_cleanup_delay.fraction =
        nansec2fraction(h_qos->durability_service.service_cleanup_delay.nanosec);

    switch (h_qos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            g_qos->durability_service.history_kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            g_qos->durability_service.history_kind = KEEP_ALL_HISTORY_QOS;
            break;
    }
    g_qos->durability_service.history_depth = h_qos->durability_service.history_depth;
    g_qos->durability_service.max_samples = h_qos->durability_service.max_samples;
    g_qos->durability_service.max_instances = h_qos->durability_service.max_instances;
    g_qos->durability_service.max_samples_per_instance =
        h_qos->durability_service.max_samples_per_instance;

    g_qos->deadline.period.seconds = h_qos->deadline.period.sec;
    g_qos->deadline.period.fraction = nansec2fraction(h_qos->deadline.period.nanosec);

    g_qos->latency_budget.duration.seconds = h_qos->latency_budget.duration.sec;
    g_qos->latency_budget.duration.fraction =
        nansec2fraction(h_qos->latency_budget.duration.nanosec);

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    g_qos->liveliness.lease_duration.seconds = h_qos->liveliness.lease_duration.sec;
    g_qos->liveliness.lease_duration.fraction =
        nansec2fraction(h_qos->liveliness.lease_duration.nanosec);

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            g_qos->reliability.kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            g_qos->reliability.kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    g_qos->reliability.max_blocking_time.seconds = h_qos->reliability.max_blocking_time.sec;
    g_qos->reliability.max_blocking_time.fraction =
        nansec2fraction(h_qos->reliability.max_blocking_time.nanosec);

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    g_qos->history.depth = h_qos->history.depth;

    g_qos->resource_limits.max_samples = h_qos->resource_limits.max_samples;
    g_qos->resource_limits.max_instances = h_qos->resource_limits.max_instances;
    g_qos->resource_limits.max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    g_qos->transport_priority.value = h_qos->transport_priority.value;

    g_qos->life_span.duration.seconds = h_qos->lifespan.duration.sec;
    g_qos->life_span.duration.fraction = nansec2fraction(h_qos->lifespan.duration.nanosec);

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            vec.push_back(val);
        }
        g_qos->user_data.value = vec;
    }

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            g_qos->ownership.kind = SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            g_qos->ownership.kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    g_qos->ownership_strength.value = h_qos->ownership_strength.value;

    g_qos->writer_data_lifecycle.autodispose_unregistered_instances =
        h_qos->writer_data_lifecycle.autodispose_unregistered_instances;

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataReaderQosFromHmwToGsdds(hmw_datareader_qos_t* h_qos,
                                                           GsReaderQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_DATAREADER_QOS_DEFAULT) {
        g_qos->resource_limits.max_samples = 50;
        g_qos->resource_limits.max_instances = 1;
        g_qos->resource_limits.max_samples_per_instance = 50;
        g_qos->durability.kind = DurabilityQosPolicyKind::VOLATILE_DURABILITY_QOS;
        g_qos->history.kind = HistoryQosPolicyKind::KEEP_ALL_HISTORY_QOS;
        g_qos->history.depth = 1;
        g_qos->reliability.kind = ReliabilityQosPolicyKind::RELIABLE_RELIABILITY_QOS;
        g_qos->ownership.kind = OwnershipQosPolicyKind::SHARED_OWNERSHIP_QOS;
        g_qos->liveliness.kind = LivelinessQosPolicyKind::AUTOMATIC_LIVELINESS_QOS;
        DataReaderAttributes datareader_attr;
        datareader_attr.commKind = 1;
        datareader_attr.isAutoOp = true;
        datareader_attr.heartbeatResponseDelay = 1;
        datareader_attr.heartbeatSuppressionDuration = 1;
        datareader_attr.ackWitchDataPerSeqNum = 10;
        g_qos->attributes = datareader_attr;
        return HMW_RETCODE_OK;
    }

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            g_qos->durability.kind = VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            g_qos->durability.kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    g_qos->deadline.period.seconds = h_qos->deadline.period.sec;
    g_qos->deadline.period.fraction = nansec2fraction(h_qos->deadline.period.nanosec);

    g_qos->latency_budget.duration.seconds = h_qos->latency_budget.duration.sec;
    g_qos->latency_budget.duration.fraction =
        nansec2fraction(h_qos->latency_budget.duration.nanosec);

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    g_qos->liveliness.lease_duration.seconds = h_qos->liveliness.lease_duration.sec;
    g_qos->liveliness.lease_duration.fraction =
        nansec2fraction(h_qos->liveliness.lease_duration.nanosec);

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            g_qos->reliability.kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            g_qos->reliability.kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    g_qos->reliability.max_blocking_time.seconds = h_qos->reliability.max_blocking_time.sec;
    g_qos->reliability.max_blocking_time.fraction =
        nansec2fraction(h_qos->reliability.max_blocking_time.nanosec);

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    g_qos->history.depth = h_qos->history.depth;

    g_qos->resource_limits.max_samples = h_qos->resource_limits.max_samples;
    g_qos->resource_limits.max_instances = h_qos->resource_limits.max_instances;
    g_qos->resource_limits.max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            vec.push_back(val);
        }
        g_qos->user_data.value = vec;
    }

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            g_qos->ownership.kind = SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            g_qos->ownership.kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    g_qos->time_based_filter.minimum_separation.seconds =
        h_qos->time_based_filter.minimum_separation.sec;
    g_qos->time_based_filter.minimum_separation.fraction =
        nansec2fraction(h_qos->time_based_filter.minimum_separation.nanosec);

    g_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.seconds =
        h_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.sec;
    g_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.fraction =
        nansec2fraction(h_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec);

    g_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.seconds =
        h_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.sec;
    g_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.fraction =
        nansec2fraction(h_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec);

    return HMW_RETCODE_OK;
}