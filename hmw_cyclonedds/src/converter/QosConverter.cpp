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

#include <cstdlib>
#include "cyclonedds/dds/ddsrt/time.h"
#include "hmw_cyclonedds/converter/QosConverter.hpp"
#include "hmw_cyclonedds/utils/StringUtils.hpp"
#include "hmw_cyclonedds/utils/log.hpp"
#include "hmw/config_loader.h"

static void SetDomainParticipantQosPresent(dds_qos_t * qos)
{
    // qos->present |= QP_USER_DATA;
}

static void SetTopicQosPresent(dds_qos_t * qos)
{
    qos->present |= QP_TOPIC_DATA |
                    QP_DURABILITY |
                    QP_DURABILITY_SERVICE |
                    QP_DEADLINE |
                    QP_LATENCY_BUDGET |
                    QP_LIVELINESS |
                    QP_RELIABILITY |
                    QP_DESTINATION_ORDER |
                    QP_HISTORY |
                    QP_RESOURCE_LIMITS |
                    QP_TRANSPORT_PRIORITY |
                    QP_LIFESPAN |
                    QP_OWNERSHIP;
}

static void SetPubSubQosPresent(dds_qos_t * qos)
{
    qos->present |= QP_DATA_REPRESENTATION |
                    QP_PARTITION |
                    QP_GROUP_DATA;
}

static void SetDataWriterQosPresent(dds_qos_t * qos)
{
    qos->present |= QP_DURABILITY |
                    QP_DURABILITY_SERVICE |
                    QP_DEADLINE |
                    QP_LATENCY_BUDGET |
                    QP_LIVELINESS |
                    QP_RELIABILITY |
                    QP_DESTINATION_ORDER |
                    QP_HISTORY |
                    QP_RESOURCE_LIMITS |
                    QP_TRANSPORT_PRIORITY |
                    QP_LIFESPAN |
                    // QP_USER_DATA |   // TODO!: enable USER_DATA present will cause cyberRT manager write fail.
                    QP_OWNERSHIP |
                    QP_OWNERSHIP_STRENGTH |
                    QP_ADLINK_WRITER_DATA_LIFECYCLE;
}
static void SetDataReaderQosPresent(dds_qos_t * qos)
{
    qos->present |= QP_DURABILITY |
                    QP_DEADLINE |
                    QP_LATENCY_BUDGET |
                    QP_LIVELINESS |
                    QP_RELIABILITY |
                    QP_DESTINATION_ORDER |
                    QP_HISTORY |
                    QP_RESOURCE_LIMITS |
                    // QP_USER_DATA |    // TODO!: enable USER_DATA present will cause cyberRT manager write fail.
                    QP_OWNERSHIP |
                    QP_TIME_BASED_FILTER |
                    QP_ADLINK_READER_DATA_LIFECYCLE;
}

static bool exceedsMaxNanoseconds(const hmw_duration_t& dur) {
    constexpr int64_t MAX_SEC = INT64_MAX / 1000000000;
    constexpr uint64_t MAX_NANOSEC = INT64_MAX % 1000000000;

    if (dur.sec > MAX_SEC) {
        return true;
    }

    else if (dur.sec == MAX_SEC && dur.nanosec > MAX_NANOSEC) {
        return true;
    }

    return false;
}

static dds_duration_t ConvertTimeDurtaitonFromHmwToCyclonedds(const hmw_duration_t& dur)
{
    if (dur.sec > HMW_INFINITE_SECONDS)
        return __INT64_MAX__;

    if (exceedsMaxNanoseconds(dur)) {
        return __INT64_MAX__;
    }

    if (dur.sec == HMW_INFINITE_SECONDS && dur.nanosec == HMW_INFINITE_NANOSECONDS) {
        return __INT64_MAX__;
    }

    return DDS_SECS(dur.sec) + dur.nanosec;
}

QosConverter* QosConverter::singleton_ = nullptr;

QosConverter::QosConverter()
{
    is_flow_controller_profiles_exist = false;
    flow_controller_name = "";
}

QosConverter* QosConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new QosConverter();
    }
    return singleton_;
}

hmw_ret_t QosConverter::SetUnicastToCycloneddsParticipantQos(hmw_domain_participant_qos_t *h_qos, std::string &config_str)
{
    if (h_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    auto seq = &h_qos->unicast_locator_seq;

    std::string expand_env_prefix = "";
    if (!getenv("CYCLONEDDS_URI")) {
        expand_env_prefix = "${CYCLONEDDS_URI}${CYCLONEDDS_URI:+,}";
    }

    if (h_qos->localhost_only == HMW_TRUE) {
        config_str = expand_env_prefix + "<General><Interfaces><NetworkInterface address=\"127.0.0.1\" /></Interfaces></General>";
        return HMW_RETCODE_OK;
    }

    uint32_t unicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);
    if (unicast_locator_num == 0)
        return HMW_RETCODE_OK;

    config_str = expand_env_prefix + "<Discovery><Peers>";
    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    for (int i = 0; i < unicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        auto ip_str = std::string((const char*)(h_locator->address),
                                  GetStringLengthInByteArray(h_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION() << "unicast_locator invalid address: " << ip_str << LOG_ENDL;
            config_str.clear();
            return HMW_RETCODE_BAD_PARAMETER;
        }

        if (ip_str.compare("127.0.0.1") == 0) {
            continue;
        }
        config_str.append("<Peer address=\"" + ip_str + "\" />");
    }
    config_str.append("</Peers></Discovery>");

    free(h_locator);
    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::SetMulticastToCycloneddsParticipantQos(hmw_domain_participant_qos_t *h_qos, std::string &config_str)
{
    if (h_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    auto seq = &h_qos->multicast_locator_seq;

    std::string expand_env_prefix = "";
    if (!getenv("CYCLONEDDS_URI")) {
        expand_env_prefix = "${CYCLONEDDS_URI}${CYCLONEDDS_URI:+,}";
    }

    // only allow multicast used in spdp.
    config_str = expand_env_prefix + "<General><AllowMulticast>spdp</AllowMulticast></General>";
    uint32_t multicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);
    if (multicast_locator_num == 0) {
        // cyclone will set default multicast 239.255.0.1
        return HMW_RETCODE_OK;
    }

    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    if (h_locator == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "calloc hmw_locator_t failed: " << LOG_ENDL;
        config_str.clear();
        return HMW_RETCODE_ERROR;
    }
    config_str.append("<Discovery><Peers>");
    for (int i = 0; i < multicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        std::string ip_str = std::string((const char*)(h_locator->address),
                                         GetStringLengthInByteArray(h_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION()
                << "multicast_locator invalid address: " << ip_str << LOG_ENDL;
            config_str.clear();
            return HMW_RETCODE_BAD_PARAMETER;
        }
        config_str.append("<Peer address=\"" + ip_str + "\" />");
    }
    config_str.append("</Peers></Discovery>");

    free(h_locator);
    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertParticipantQosFromHmwToCyclonedds(hmw_domain_participant_qos_t* h_qos,
                                                              dds_qos_t* c_qos)
{
    if (c_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "cyclonedds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_PARTICIPANT_QOS_DEFAULT) {
        return HMW_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (0l != seq_size) {
        c_qos->user_data.length = seq_size;
        c_qos->user_data.value = (uint8_t *)malloc(c_qos->user_data.length);
        for (int i = 0; i < seq_size; i++) {
            uint8_t val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            memcpy(c_qos->user_data.value + i, &val, sizeof(uint8_t));
        }
    }

    c_qos->entity_factory.autoenable_created_entities = h_qos->entity_factory.autoenable_created_entities;

    if (h_qos->participant_name) {
        dds_qset_entity_name(c_qos, h_qos->participant_name);
    }
    SetDomainParticipantQosPresent(c_qos);
    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertPublisherQosFromHmwToCyclonedds(hmw_publisher_qos_t* h_qos,
                                                            dds_qos_t* c_qos)
{
    if (c_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "cyclonedds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_PUBLISHER_QOS_DEFAULT) {
        dds_copy_qos(c_qos, &ddsi_default_qos_publisher_subscriber);
        return HMW_RETCODE_OK;
    }

    switch (h_qos->presentation.access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            c_qos->presentation.access_scope = DDS_PRESENTATION_INSTANCE;
            break;
        case HMW_TOPIC_PRESENTATION_QOS:
            c_qos->presentation.access_scope = DDS_PRESENTATION_TOPIC;
            break;
        case HMW_GROUP_PRESENTATION_QOS:
            c_qos->presentation.access_scope = DDS_PRESENTATION_GROUP;
            break;
    }
    c_qos->presentation.coherent_access = h_qos->presentation.coherent_access;
    c_qos->presentation.ordered_access = h_qos->presentation.ordered_access;

    c_qos->entity_factory.autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->group_data.value);
    if (0l != seq_size) {
        c_qos->group_data.length = seq_size;
        c_qos->group_data.value = (uint8_t *)malloc(c_qos->group_data.length);
        for (int i = 0; i < seq_size; i++) {
            uint8_t val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->group_data.value, i, &val);
            memcpy(c_qos->group_data.value + i, &val, sizeof(uint8_t));
        }
    }

    int partition_name_size = string_seq_size(&h_qos->partition.name);
    if (h_qos->partition.name.length > 0 && partition_name_size > 0) {
        dds_qset_partition(c_qos, h_qos->partition.name.length, (const char **)(&h_qos->partition.name.strs->str));
    }

    SetPubSubQosPresent(c_qos);
    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertSubscriberQosFromHmwToCyclonedds(hmw_subscriber_qos_t* h_qos,
                                                            dds_qos_t* c_qos)
{
    if (c_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "cyclonedds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_SUBSCRIBER_QOS_DEFAULT) {
        dds_copy_qos(c_qos, &ddsi_default_qos_publisher_subscriber);
        return HMW_RETCODE_OK;
    }

    switch (h_qos->presentation.access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            c_qos->presentation.access_scope = DDS_PRESENTATION_INSTANCE;
            break;
        case HMW_TOPIC_PRESENTATION_QOS:
            c_qos->presentation.access_scope = DDS_PRESENTATION_INSTANCE;
            break;
        case HMW_GROUP_PRESENTATION_QOS:
            c_qos->presentation.access_scope = DDS_PRESENTATION_GROUP;
            break;
    }
    c_qos->presentation.coherent_access = h_qos->presentation.coherent_access;
    c_qos->presentation.ordered_access = h_qos->presentation.ordered_access;

    c_qos->entity_factory.autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->group_data.value);
    if (0l != seq_size) {
        c_qos->group_data.length = seq_size;
        c_qos->group_data.value = (uint8_t *)malloc(c_qos->group_data.length);
        for (int i = 0; i < seq_size; i++) {
            uint8_t val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->group_data.value, i, &val);
            memcpy(c_qos->group_data.value + i, &val, sizeof(uint8_t));
        }
    }

    int partition_name_size = string_seq_size(&h_qos->partition.name);
    if (h_qos->partition.name.length > 0 && partition_name_size > 0) {
        dds_qset_partition(c_qos, h_qos->partition.name.length, (const char **)(&h_qos->partition.name.strs->str));
    }

    SetPubSubQosPresent(c_qos);
    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertTopicQosFromHmwToCyclonedds(hmw_topic_qos_t* h_qos, dds_qos_t* c_qos)
{
    if (c_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "cyclonedds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_TOPIC_QOS_DEFAULT) {
        dds_copy_qos(c_qos, &ddsi_default_qos_topic);
        return HMW_RETCODE_OK;
    }
    int seq_size = SIZE_SEQUENCE(octet, &h_qos->topic_data.value);
    if (0l != seq_size) {
        c_qos->topic_data.length = seq_size;
        c_qos->topic_data.value = (uint8_t *)malloc(c_qos->topic_data.length);
        for (int i = 0; i < seq_size; i++) {
            uint8_t val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->topic_data.value, i, &val);
            memcpy(c_qos->topic_data.value + i, &val, sizeof(uint8_t));
        }
    }

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_VOLATILE;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_TRANSIENT_LOCAL;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_TRANSIENT;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_PERSISTENT;
            break;
    }

    c_qos->durability_service.service_cleanup_delay
        = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->durability_service.service_cleanup_delay);

    switch (h_qos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            c_qos->durability_service.history.kind = DDS_HISTORY_KEEP_LAST;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            c_qos->durability_service.history.kind = DDS_HISTORY_KEEP_ALL;
            break;
    }
    c_qos->durability_service.history.depth = h_qos->durability_service.history_depth;
    c_qos->durability_service.resource_limits.max_samples = h_qos->durability_service.max_samples;
    c_qos->durability_service.resource_limits.max_instances = h_qos->durability_service.max_instances;
    c_qos->durability_service.resource_limits.max_samples_per_instance =
        h_qos->durability_service.max_samples_per_instance;

    c_qos->deadline.deadline = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->deadline.period);

    c_qos->latency_budget.duration = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->latency_budget.duration);

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            c_qos->liveliness.kind = DDS_LIVELINESS_AUTOMATIC;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            c_qos->liveliness.kind = DDS_LIVELINESS_MANUAL_BY_PARTICIPANT;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            c_qos->liveliness.kind = DDS_LIVELINESS_MANUAL_BY_TOPIC;
            break;
    }

    c_qos->liveliness.lease_duration = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->liveliness.lease_duration);

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_BEST_EFFORT;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_RELIABLE;
            break;
    }
    c_qos->reliability.max_blocking_time = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->reliability.max_blocking_time);

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            c_qos->destination_order.kind = DDS_DESTINATIONORDER_BY_RECEPTION_TIMESTAMP;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            c_qos->destination_order.kind = DDS_DESTINATIONORDER_BY_SOURCE_TIMESTAMP;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            c_qos->history.kind = DDS_HISTORY_KEEP_LAST;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            c_qos->history.kind = DDS_HISTORY_KEEP_ALL;
            break;
    }
    c_qos->history.depth = h_qos->history.depth;

    c_qos->resource_limits.max_samples = h_qos->resource_limits.max_samples;
    c_qos->resource_limits.max_instances = h_qos->resource_limits.max_instances;
    c_qos->resource_limits.max_samples_per_instance = h_qos->resource_limits.max_samples_per_instance;

    c_qos->transport_priority.value = h_qos->transport_priority.value;

    c_qos->lifespan.duration = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->lifespan.duration);

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            c_qos->ownership.kind = DDS_OWNERSHIP_SHARED;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            c_qos->ownership.kind = DDS_OWNERSHIP_EXCLUSIVE;
            break;
    }

    SetTopicQosPresent(c_qos);
    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataWriterQosFromHmwToCyclonedds(hmw_datawriter_qos_t* h_qos,
                                                             dds_qos_t* c_qos)
{
    if (c_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "cyclonedds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_DATAWRITER_QOS_DEFAULT) {
        dds_copy_qos(c_qos, &ddsi_default_qos_writer);
        return HMW_RETCODE_OK;
    }

    c_qos->present |= QP_TIME_BASED_FILTER;
    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_VOLATILE;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_TRANSIENT_LOCAL;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_TRANSIENT;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_PERSISTENT;
            break;
    }

    c_qos->durability_service.service_cleanup_delay
        = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->durability_service.service_cleanup_delay);
    switch (h_qos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            c_qos->durability_service.history.kind = DDS_HISTORY_KEEP_LAST;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            c_qos->durability_service.history.kind = DDS_HISTORY_KEEP_ALL;
            break;
    }
    c_qos->durability_service.history.depth = h_qos->durability_service.history_depth;
    c_qos->durability_service.resource_limits.max_samples = h_qos->durability_service.max_samples;
    c_qos->durability_service.resource_limits.max_instances = h_qos->durability_service.max_instances;
    c_qos->durability_service.resource_limits.max_samples_per_instance = h_qos->durability_service.max_samples_per_instance;

    c_qos->deadline.deadline = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->deadline.period); // DDS_INFINITY

    c_qos->latency_budget.duration = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->latency_budget.duration);

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            c_qos->liveliness.kind = DDS_LIVELINESS_AUTOMATIC;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            c_qos->liveliness.kind = DDS_LIVELINESS_MANUAL_BY_PARTICIPANT;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            c_qos->liveliness.kind = DDS_LIVELINESS_MANUAL_BY_TOPIC;
            break;
    }

    c_qos->liveliness.lease_duration = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->liveliness.lease_duration); //DDS_INFINITY;

    switch (h_qos->reliability.kind) {
        default:
        case HMW_RELIABLE_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_RELIABLE;
            break;
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_BEST_EFFORT;
            break;
    }
    c_qos->reliability.max_blocking_time = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->reliability.max_blocking_time);

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            c_qos->destination_order.kind = DDS_DESTINATIONORDER_BY_RECEPTION_TIMESTAMP;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            c_qos->destination_order.kind = DDS_DESTINATIONORDER_BY_SOURCE_TIMESTAMP;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            c_qos->history.kind = DDS_HISTORY_KEEP_LAST;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            c_qos->history.kind = DDS_HISTORY_KEEP_ALL;
            break;
    }
    c_qos->history.depth = h_qos->history.depth;

    c_qos->resource_limits.max_samples = h_qos->resource_limits.max_samples;
    c_qos->resource_limits.max_instances = h_qos->resource_limits.max_instances;
    c_qos->resource_limits.max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    c_qos->transport_priority.value = h_qos->transport_priority.value;

    c_qos->lifespan.duration = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->lifespan.duration); // DDS_INFINITY;

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (seq_size > 0) {
        uint8_t *user_data_value = new uint8_t[seq_size]();
        for (int i = 0; i < seq_size; i++) {
            uint8_t val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            memcpy(user_data_value + i, &val, sizeof(uint8_t));
        }
        dds_qset_userdata(c_qos, user_data_value, seq_size);
        delete[] user_data_value;
    }

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            c_qos->ownership.kind = DDS_OWNERSHIP_SHARED;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            c_qos->ownership.kind = DDS_OWNERSHIP_EXCLUSIVE;
            break;
    }

    c_qos->ownership_strength.value = h_qos->ownership_strength.value;

    c_qos->writer_data_lifecycle.autodispose_unregistered_instances =
        h_qos->writer_data_lifecycle.autodispose_unregistered_instances;

    // flow controller
    if (is_flow_controller_profiles_exist && !flow_controller_name.empty()) {
        /* ... */
    }
    SetDataWriterQosPresent(c_qos);
    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataReaderQosFromHmwToCyclonedds(hmw_datareader_qos_t* h_qos,
                                                             dds_qos_t* c_qos)
{
    if (c_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "cyclonedds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_DATAREADER_QOS_DEFAULT) {
        dds_copy_qos(c_qos, &ddsi_default_qos_reader);
        return HMW_RETCODE_OK;
    }
    // c_qos->present |= QP_TIME_BASED_FILTER;

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_VOLATILE;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_TRANSIENT_LOCAL;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_TRANSIENT;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            c_qos->durability.kind = DDS_DURABILITY_PERSISTENT;
            break;
    }

    c_qos->deadline.deadline = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->deadline.period); // DDS_INFINITY;

    c_qos->latency_budget.duration = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->latency_budget.duration);

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            c_qos->liveliness.kind = DDS_LIVELINESS_AUTOMATIC;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            c_qos->liveliness.kind = DDS_LIVELINESS_MANUAL_BY_PARTICIPANT;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            c_qos->liveliness.kind = DDS_LIVELINESS_MANUAL_BY_TOPIC;
            break;
    }
    c_qos->liveliness.lease_duration = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->liveliness.lease_duration); // DDS_INFINITY;

    switch (h_qos->reliability.kind) {
        default:
        case HMW_RELIABLE_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_RELIABLE;
            break;
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_BEST_EFFORT;
            break;
    }
    c_qos->reliability.max_blocking_time = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->reliability.max_blocking_time);

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            c_qos->destination_order.kind = DDS_DESTINATIONORDER_BY_RECEPTION_TIMESTAMP;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            c_qos->destination_order.kind = DDS_DESTINATIONORDER_BY_SOURCE_TIMESTAMP;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            c_qos->history.kind = DDS_HISTORY_KEEP_LAST;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            c_qos->history.kind = DDS_HISTORY_KEEP_ALL;
            break;
    }
    c_qos->history.depth = h_qos->history.depth;

    c_qos->resource_limits.max_samples = h_qos->resource_limits.max_samples;
    c_qos->resource_limits.max_instances = h_qos->resource_limits.max_instances;
    c_qos->resource_limits.max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (seq_size > 0) {
        uint8_t *user_data_value = new uint8_t[seq_size]();
        for (int i = 0; i < seq_size; i++) {
            uint8_t val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            memcpy(user_data_value + i, &val, sizeof(uint8_t));
        }
        dds_qset_userdata(c_qos, user_data_value, seq_size);
        delete[] user_data_value;
    }

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            c_qos->ownership.kind = DDS_OWNERSHIP_SHARED;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            c_qos->ownership.kind = DDS_OWNERSHIP_EXCLUSIVE;
            break;
    }

    c_qos->time_based_filter.minimum_separation = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->time_based_filter.minimum_separation);

    c_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay); // DDS_INFINITY;

    c_qos->reader_data_lifecycle.autopurge_disposed_samples_delay = ConvertTimeDurtaitonFromHmwToCyclonedds(h_qos->reader_data_lifecycle.autopurge_disposed_samples_delay); // DDS_INFINITY;

    SetDataReaderQosPresent(c_qos);
    return HMW_RETCODE_OK;
}
