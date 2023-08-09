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

#include "dal_greenstonedds/converter/QosConverter.hpp"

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

dal_ret_t
QosConverter::SetMulticastLocatorsToGsddsParticipantQos(dal_domain_participant_qos_t* d_qos,
                                                        GsParticipantQosPtr& g_qos)
{
    auto seq = &d_qos->multicast_locator_seq;
    if (seq == nullptr || g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return DAL_RETCODE_ERROR;
    }

    uint32_t multicast_locator_num = SIZE_SEQUENCE(dal_locator_t, seq);
    if (multicast_locator_num == 0) {
        std::string default_multicast_locator = "239.255.0.5";
        Locator_t g_locator;
        g_locator.setAddress((octet*)default_multicast_locator.c_str());
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficMulticastLocatorList.push_back(
            g_locator);
        return DAL_RETCODE_OK;
    }

    dal_locator_t* d_locator = (dal_locator_t*)calloc(sizeof(dal_locator_t), 1);
    if (d_locator == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "calloc dal_locator_t failed: " << LOG_ENDL;
        return DAL_RETCODE_ERROR;
    }
    for (int i = 0; i < multicast_locator_num; i++) {
        memset(d_locator, 0, sizeof(dal_locator_t));
        GET_ELEMENT_SEQUENCE(dal_locator_t, seq, i, d_locator);
        std::string ip_str = std::string((const char*)(d_locator->address),
                                         GetStringLengthInByteArray(d_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION()
                << "multicast_locator invalid address: " << ip_str << LOG_ENDL;
            return DAL_RETCODE_BAD_PARAMETER;
        }

        Locator_t g_locator;
        g_locator.kind = LocatorKindConverter::GetInstance()->ConvertLocatorkindFromDalToFastdds(
            (*d_locator).kind);
        g_locator.setAddress((octet*)ip_str.c_str());
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficMulticastLocatorList.push_back(
            g_locator);
    }
    free(d_locator);

    return DAL_RETCODE_OK;
}

dal_ret_t QosConverter::SetUnicastLocatorsToGsddsParticipantQos(dal_domain_participant_qos_t* d_qos,
                                                                GsParticipantQosPtr& g_qos)
{
    auto seq = &d_qos->unicast_locator_seq;
    if (seq == nullptr || g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return DAL_RETCODE_ERROR;
    }

    if (d_qos->localhost_only == DAL_TRUE) {
        Locator_t g_locator;
        g_locator.kind = LOCATOR_KIND_UDPv4;
        std::string local_host_ip = "127.0.0.1";
        g_locator.setAddress((octet*)local_host_ip.c_str());
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficUnicastLocatorList.clear();
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficUnicastLocatorList.push_back(
            g_locator);

        return DAL_RETCODE_OK;
    }

    uint32_t unicast_locator_num = SIZE_SEQUENCE(dal_locator_t, seq);

    if (unicast_locator_num == 0)
        return DAL_RETCODE_OK;

    g_qos->rtps_participant_attributes.spdpAttributes.metatrafficUnicastLocatorList.clear();

    dal_locator_t* d_locator = (dal_locator_t*)calloc(sizeof(dal_locator_t), 1);
    for (int i = 0; i < unicast_locator_num; i++) {
        memset(d_locator, 0, sizeof(dal_locator_t));
        GET_ELEMENT_SEQUENCE(dal_locator_t, seq, i, d_locator);
        auto ip_str = std::string((const char*)(d_locator->address),
                                  GetStringLengthInByteArray(d_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION() << "unicast_locator invalid address: " << ip_str << LOG_ENDL;
            return DAL_RETCODE_BAD_PARAMETER;
        }
        // In greenstoneDDS, if set 127.0.0.1 to unicast_locator_list, between-host-communication
        // will fail.
        if (ip_str.compare("127.0.0.1") == 0) {
            continue;
        }

        Locator_t g_locator;
        g_locator.kind = LocatorKindConverter::GetInstance()->ConvertLocatorkindFromDalToFastdds(
            d_locator->kind);
        g_locator.setAddress((octet*)ip_str.c_str());
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficUnicastLocatorList.push_back(
            g_locator);
    }
    free(d_locator);

    return DAL_RETCODE_OK;
}

dal_ret_t QosConverter::ConvertParticipantQosFromDalToGsdds(dal_domain_participant_qos_t* d_qos,
                                                            GsParticipantQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return DAL_RETCODE_ERROR;
    }

    if (d_qos == DAL_PARTICIPANT_QOS_DEFAULT) {
        // if 239.255.0.5 not in multicast_locator_list, add it.
        std::string def_multicast_locator = "239.255.0.5";
        auto multicast_locator_list =
            g_qos->rtps_participant_attributes.spdpAttributes.metatrafficMulticastLocatorList;
        if (multicast_locator_list.size() == 0) {
            Locator_t g_locator;
            g_locator.setAddress((octet*)def_multicast_locator.c_str());
            g_qos->rtps_participant_attributes.spdpAttributes.metatrafficMulticastLocatorList
                .push_back(g_locator);
            return DAL_RETCODE_OK;
        }

        for (auto locator : multicast_locator_list) {
            const char* addr = (const char*)locator.getAddress();
            if (strcmp(addr, def_multicast_locator.c_str()) == 0)
                return DAL_RETCODE_OK;
        }

        Locator_t g_locator;
        g_locator.setAddress((octet*)def_multicast_locator.c_str());
        g_qos->rtps_participant_attributes.spdpAttributes.metatrafficMulticastLocatorList.push_back(
            g_locator);
        return DAL_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &d_qos->user_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &d_qos->user_data.value, i, &val);
            vec.push_back(val);
            g_qos->user_data.value.push_back(val);
        }
    }
    g_qos->entity_factory.autoenable_created_entities =
        d_qos->entity_factory.autoenable_created_entities;
    SetMulticastLocatorsToGsddsParticipantQos(d_qos, g_qos);
    SetUnicastLocatorsToGsddsParticipantQos(d_qos, g_qos);

    return DAL_RETCODE_OK;
}

dal_ret_t QosConverter::ConvertPublisherQosFromDalToGsdds(dal_publisher_qos_t* d_qos,
                                                          GsPublisherQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return DAL_RETCODE_ERROR;
    }
    if (d_qos == DAL_PUBLISHER_QOS_DEFAULT) {
        return DAL_RETCODE_OK;
    }

    switch (d_qos->presentation.access_scope) {
        default:
        case DAL_INSTANCE_PRESENTATION_QOS:
            g_qos->presentation.access_scope = INSTANCE_PRESENTATION_QOS;
            break;
        case DAL_TOPIC_PRESENTATION_QOS:
            g_qos->presentation.access_scope = TOPIC_PRESENTATION_QOS;
            break;
        case DAL_GROUP_PRESENTATION_QOS:
            g_qos->presentation.access_scope = GROUP_PRESENTATION_QOS;
            break;
    }
    g_qos->presentation.coherent_access = d_qos->presentation.coherent_access;
    g_qos->presentation.ordered_access = d_qos->presentation.ordered_access;

    // TODO: dal_partition_qos_policy_t

    int seq_size = SIZE_SEQUENCE(octet, &d_qos->group_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &d_qos->group_data.value, i, &val);
            g_qos->group_data.value.push_back(val);
        }
    }

    g_qos->entity_factory.autoenable_created_entities =
        d_qos->entity_factory.autoenable_created_entities;

    return DAL_RETCODE_OK;
}

dal_ret_t QosConverter::ConvertSubscriberQosFromDalToGsdds(dal_subscriber_qos_t* d_qos,
                                                           GsSubscriberQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return DAL_RETCODE_ERROR;
    }
    if (d_qos == DAL_SUBSCRIBER_QOS_DEFAULT) {
        return DAL_RETCODE_OK;
    }

    switch (d_qos->presentation.access_scope) {
        default:
        case DAL_INSTANCE_PRESENTATION_QOS:
            g_qos->presentation.access_scope = INSTANCE_PRESENTATION_QOS;
            break;
        case DAL_TOPIC_PRESENTATION_QOS:
            g_qos->presentation.access_scope = TOPIC_PRESENTATION_QOS;
            break;
        case DAL_GROUP_PRESENTATION_QOS:
            g_qos->presentation.access_scope = GROUP_PRESENTATION_QOS;
            break;
    }
    g_qos->presentation.coherent_access = d_qos->presentation.coherent_access;
    g_qos->presentation.ordered_access = d_qos->presentation.ordered_access;

    // TODO: dal_partition_qos_policy_t

    int seq_size = SIZE_SEQUENCE(octet, &d_qos->group_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &d_qos->group_data.value, i, &val);
            g_qos->group_data.value.push_back(val);
        }
    }

    g_qos->entity_factory.autoenable_created_entities =
        d_qos->entity_factory.autoenable_created_entities;

    return DAL_RETCODE_OK;
}

inline uint32_t nansec2fraction(uint64_t nansec)
{
    return nansec * (1L << 32L) / 1000000000L;
}

dal_ret_t QosConverter::ConvertTopicQosFromDalToGsdds(dal_topic_qos_t* d_qos, GsTopicQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return DAL_RETCODE_ERROR;
    }
    if (d_qos == DAL_TOPIC_QOS_DEFAULT) {
        return DAL_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &d_qos->topic_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &d_qos->topic_data.value, i, &val);
            g_qos->topic_data.value.push_back(val);
        }
    }

    switch (d_qos->durability.kind) {
        default:
        case DAL_VOLATILE_DURABILITY_QOS:
            g_qos->durability.kind = VOLATILE_DURABILITY_QOS;
            break;
        case DAL_TRANSIENT_LOCAL_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case DAL_TRANSIENT_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_DURABILITY_QOS;
            break;
        case DAL_PERSISTENT_DURABILITY_QOS:
            g_qos->durability.kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    g_qos->durability_service.service_cleanup_delay.seconds =
        d_qos->durability_service.service_cleanup_delay.sec & 0x00000000FFFFFFFF;

    g_qos->durability_service.service_cleanup_delay.fraction =
        nansec2fraction(d_qos->durability_service.service_cleanup_delay.nanosec);

    switch (d_qos->durability_service.history_kind) {
        default:
        case DAL_KEEP_LAST_HISTORY_QOS:
            g_qos->durability_service.history_kind = KEEP_LAST_HISTORY_QOS;
            break;
        case DAL_KEEP_ALL_HISTORY_QOS:
            g_qos->durability_service.history_kind = KEEP_ALL_HISTORY_QOS;
            break;
    }
    g_qos->durability_service.history_depth = d_qos->durability_service.history_depth;
    g_qos->durability_service.max_samples = d_qos->durability_service.max_samples;
    g_qos->durability_service.max_instances = d_qos->durability_service.max_instances;
    g_qos->durability_service.max_samples_per_instance =
        d_qos->durability_service.max_samples_per_instance;

    g_qos->deadline.period.seconds = d_qos->deadline.period.sec;
    g_qos->deadline.period.fraction = nansec2fraction(d_qos->deadline.period.nanosec);

    g_qos->latency_budget.duration.seconds = d_qos->latency_budget.duration.sec;
    g_qos->latency_budget.duration.fraction =
        nansec2fraction(d_qos->latency_budget.duration.nanosec);

    switch (d_qos->liveliness.kind) {
        default:
        case DAL_AUTOMATIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case DAL_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case DAL_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    g_qos->liveliness.lease_duration.seconds = d_qos->liveliness.lease_duration.sec;
    g_qos->liveliness.lease_duration.fraction =
        nansec2fraction(d_qos->liveliness.lease_duration.nanosec);

    switch (d_qos->reliability.kind) {
        default:
        case DAL_BEST_EFFORT_RELIABILITY_QOS:
            g_qos->reliability.kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case DAL_RELIABLE_RELIABILITY_QOS:
            g_qos->reliability.kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    g_qos->reliability.max_blocking_time.seconds = d_qos->reliability.max_blocking_time.sec;
    g_qos->reliability.max_blocking_time.fraction =
        nansec2fraction(d_qos->reliability.max_blocking_time.nanosec);

    switch (d_qos->destination_order.kind) {
        default:
        case DAL_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case DAL_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (d_qos->history.kind) {
        default:
        case DAL_KEEP_LAST_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
        case DAL_KEEP_ALL_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    g_qos->history.depth = d_qos->history.depth;

    g_qos->resource_limits.max_samples = d_qos->resource_limits.max_samples;
    g_qos->resource_limits.max_instances = d_qos->resource_limits.max_instances;
    g_qos->resource_limits.max_samples_per_instance =
        d_qos->resource_limits.max_samples_per_instance;

    g_qos->transport_priority.value = d_qos->transport_priority.value;

    g_qos->lifespan.duration.seconds = d_qos->lifespan.duration.sec;
    g_qos->lifespan.duration.fraction = nansec2fraction(d_qos->lifespan.duration.nanosec);

    switch (d_qos->ownership.kind) {
        default:
        case DAL_SHARED_OWNERSHIP_QOS:
            g_qos->ownership.kind = SHARED_OWNERSHIP_QOS;
            break;
        case DAL_EXCLUSIVE_OWNERSHIP_QOS:
            g_qos->ownership.kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    return DAL_RETCODE_OK;
}

dal_ret_t QosConverter::ConvertDataWriterQosFromDalToGsdds(dal_datawriter_qos_t* d_qos,
                                                           GsWriterQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return DAL_RETCODE_ERROR;
    }
    if (d_qos == DAL_DATAWRITER_QOS_DEFAULT) {
        return DAL_RETCODE_OK;
    }

    switch (d_qos->durability.kind) {
        default:
        case DAL_VOLATILE_DURABILITY_QOS:
            g_qos->durability.kind = VOLATILE_DURABILITY_QOS;
            break;
        case DAL_TRANSIENT_LOCAL_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case DAL_TRANSIENT_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_DURABILITY_QOS;
            break;
        case DAL_PERSISTENT_DURABILITY_QOS:
            g_qos->durability.kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    g_qos->durability_service.service_cleanup_delay.seconds =
        d_qos->durability_service.service_cleanup_delay.sec;
    g_qos->durability_service.service_cleanup_delay.fraction =
        nansec2fraction(d_qos->durability_service.service_cleanup_delay.nanosec);

    switch (d_qos->durability_service.history_kind) {
        default:
        case DAL_KEEP_LAST_HISTORY_QOS:
            g_qos->durability_service.history_kind = KEEP_LAST_HISTORY_QOS;
            break;
        case DAL_KEEP_ALL_HISTORY_QOS:
            g_qos->durability_service.history_kind = KEEP_ALL_HISTORY_QOS;
            break;
    }
    g_qos->durability_service.history_depth = d_qos->durability_service.history_depth;
    g_qos->durability_service.max_samples = d_qos->durability_service.max_samples;
    g_qos->durability_service.max_instances = d_qos->durability_service.max_instances;
    g_qos->durability_service.max_samples_per_instance =
        d_qos->durability_service.max_samples_per_instance;

    g_qos->deadline.period.seconds = d_qos->deadline.period.sec;
    g_qos->deadline.period.fraction = nansec2fraction(d_qos->deadline.period.nanosec);

    g_qos->latency_budget.duration.seconds = d_qos->latency_budget.duration.sec;
    g_qos->latency_budget.duration.fraction =
        nansec2fraction(d_qos->latency_budget.duration.nanosec);

    switch (d_qos->liveliness.kind) {
        default:
        case DAL_AUTOMATIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case DAL_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case DAL_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    g_qos->liveliness.lease_duration.seconds = d_qos->liveliness.lease_duration.sec;
    g_qos->liveliness.lease_duration.fraction =
        nansec2fraction(d_qos->liveliness.lease_duration.nanosec);

    switch (d_qos->reliability.kind) {
        default:
        case DAL_BEST_EFFORT_RELIABILITY_QOS:
            g_qos->reliability.kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case DAL_RELIABLE_RELIABILITY_QOS:
            g_qos->reliability.kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    g_qos->reliability.max_blocking_time.seconds = d_qos->reliability.max_blocking_time.sec;
    g_qos->reliability.max_blocking_time.fraction =
        nansec2fraction(d_qos->reliability.max_blocking_time.nanosec);

    switch (d_qos->destination_order.kind) {
        default:
        case DAL_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case DAL_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (d_qos->history.kind) {
        default:
        case DAL_KEEP_LAST_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
        case DAL_KEEP_ALL_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    g_qos->history.depth = d_qos->history.depth;

    g_qos->resource_limits.max_samples = d_qos->resource_limits.max_samples;
    g_qos->resource_limits.max_instances = d_qos->resource_limits.max_instances;
    g_qos->resource_limits.max_samples_per_instance =
        d_qos->resource_limits.max_samples_per_instance;

    g_qos->transport_priority.value = d_qos->transport_priority.value;

    g_qos->life_span.duration.seconds = d_qos->lifespan.duration.sec;
    g_qos->life_span.duration.fraction = nansec2fraction(d_qos->lifespan.duration.nanosec);

    int seq_size = SIZE_SEQUENCE(octet, &d_qos->user_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &d_qos->user_data.value, i, &val);
            vec.push_back(val);
        }
        g_qos->user_data.value = vec;
    }

    switch (d_qos->ownership.kind) {
        default:
        case DAL_SHARED_OWNERSHIP_QOS:
            g_qos->ownership.kind = SHARED_OWNERSHIP_QOS;
            break;
        case DAL_EXCLUSIVE_OWNERSHIP_QOS:
            g_qos->ownership.kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    g_qos->ownership_strength.value = d_qos->ownership_strength.value;

    g_qos->writer_data_lifecycle.autodispose_unregistered_instances =
        d_qos->writer_data_lifecycle.autodispose_unregistered_instances;

    return DAL_RETCODE_OK;
}

dal_ret_t QosConverter::ConvertDataReaderQosFromDalToGsdds(dal_datareader_qos_t* d_qos,
                                                           GsReaderQosPtr& g_qos)
{
    if (g_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return DAL_RETCODE_ERROR;
    }
    if (d_qos == DAL_DATAREADER_QOS_DEFAULT) {
        return DAL_RETCODE_OK;
    }

    switch (d_qos->durability.kind) {
        default:
        case DAL_VOLATILE_DURABILITY_QOS:
            g_qos->durability.kind = VOLATILE_DURABILITY_QOS;
            break;
        case DAL_TRANSIENT_LOCAL_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case DAL_TRANSIENT_DURABILITY_QOS:
            g_qos->durability.kind = TRANSIENT_DURABILITY_QOS;
            break;
        case DAL_PERSISTENT_DURABILITY_QOS:
            g_qos->durability.kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    g_qos->deadline.period.seconds = d_qos->deadline.period.sec;
    g_qos->deadline.period.fraction = nansec2fraction(d_qos->deadline.period.nanosec);

    g_qos->latency_budget.duration.seconds = d_qos->latency_budget.duration.sec;
    g_qos->latency_budget.duration.fraction =
        nansec2fraction(d_qos->latency_budget.duration.nanosec);

    switch (d_qos->liveliness.kind) {
        default:
        case DAL_AUTOMATIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case DAL_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case DAL_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            g_qos->liveliness.kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    g_qos->liveliness.lease_duration.seconds = d_qos->liveliness.lease_duration.sec;
    g_qos->liveliness.lease_duration.fraction =
        nansec2fraction(d_qos->liveliness.lease_duration.nanosec);

    switch (d_qos->reliability.kind) {
        default:
        case DAL_BEST_EFFORT_RELIABILITY_QOS:
            g_qos->reliability.kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case DAL_RELIABLE_RELIABILITY_QOS:
            g_qos->reliability.kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    g_qos->reliability.max_blocking_time.seconds = d_qos->reliability.max_blocking_time.sec;
    g_qos->reliability.max_blocking_time.fraction =
        nansec2fraction(d_qos->reliability.max_blocking_time.nanosec);

    switch (d_qos->destination_order.kind) {
        default:
        case DAL_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case DAL_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            g_qos->destination_order.kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (d_qos->history.kind) {
        default:
        case DAL_KEEP_LAST_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
        case DAL_KEEP_ALL_HISTORY_QOS:
            g_qos->history.kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    g_qos->history.depth = d_qos->history.depth;

    g_qos->resource_limits.max_samples = d_qos->resource_limits.max_samples;
    g_qos->resource_limits.max_instances = d_qos->resource_limits.max_instances;
    g_qos->resource_limits.max_samples_per_instance =
        d_qos->resource_limits.max_samples_per_instance;

    int seq_size = SIZE_SEQUENCE(octet, &d_qos->user_data.value);
    if (0l != seq_size) {
        std::vector<octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &d_qos->user_data.value, i, &val);
            vec.push_back(val);
        }
        g_qos->user_data.value = vec;
    }

    switch (d_qos->ownership.kind) {
        default:
        case DAL_SHARED_OWNERSHIP_QOS:
            g_qos->ownership.kind = SHARED_OWNERSHIP_QOS;
            break;
        case DAL_EXCLUSIVE_OWNERSHIP_QOS:
            g_qos->ownership.kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    g_qos->time_based_filter.minimum_separation.seconds =
        d_qos->time_based_filter.minimum_separation.sec;
    g_qos->time_based_filter.minimum_separation.fraction =
        nansec2fraction(d_qos->time_based_filter.minimum_separation.nanosec);

    g_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.seconds =
        d_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.sec;
    g_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.fraction =
        nansec2fraction(d_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec);

    g_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.seconds =
        d_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.sec;
    g_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.fraction =
        nansec2fraction(d_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec);

    return DAL_RETCODE_OK;
}