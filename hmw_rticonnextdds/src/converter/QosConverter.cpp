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
#include "hmw_rticonnextdds/converter/QosConverter.hpp"
#include "hmw_rticonnextdds/utils/StringUtils.hpp"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw/config_loader.h"

QosConverter* QosConverter::singleton_ = nullptr;

QosConverter::QosConverter() {}

QosConverter* QosConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new QosConverter();
    }
    return singleton_;
}

hmw_ret_t QosConverter::SetUnicastToRtiddsParticipantQos(hmw_domain_participant_qos_t* h_qos,
                                                         DDS_DomainParticipantQos* r_qos)
{
    if (h_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    auto seq = &h_qos->unicast_locator_seq;

    if (h_qos->localhost_only == HMW_TRUE) {
        return HMW_RETCODE_OK;
    }

    uint32_t unicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);
    if (unicast_locator_num == 0)
        return HMW_RETCODE_OK;

    DDS_Long unicast_arr_length = unicast_locator_num;
    DDS_TransportUnicastSettings_t* unicast_array =
        new DDS_TransportUnicastSettings_t[unicast_arr_length];

    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    for (int i = 0; i < unicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        auto ip_str = std::string((const char*)(h_locator->address),
                                  GetStringLengthInByteArray(h_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION() << "unicast_locator invalid address: " << ip_str << LOG_ENDL;
            return HMW_RETCODE_BAD_PARAMETER;
        }
        if (ip_str.compare("127.0.0.1") == 0) {
            continue;
        }
        unicast_array->receive_port = h_locator->port;
        const char* ip_arr[4];
        for (int i = 0; i < 4; i++) {
            ip_arr[i] = ips[i].c_str();
        }
        // unicast_array->transports.from_array(ip_arr, 4);
        DDS_StringSeq_from_array(&unicast_array->transports, ip_arr, 4);
    }

    // r_qos->default_unicast.value.from_array(unicast_array, unicast_arr_length);
    DDS_TransportUnicastSettingsSeq_from_array(
        &r_qos->default_unicast.value, unicast_array, unicast_arr_length);

    delete[] unicast_array;
    free(h_locator);
    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::SetMulticastToRtiddsParticipantQos(hmw_domain_participant_qos_t* h_qos,
                                                           DDS_DomainParticipantQos* r_qos)
{
    if (h_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invaild params: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    auto seq = &h_qos->multicast_locator_seq;

    // only allow multicast used in spdp.
    uint32_t multicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);
    if (multicast_locator_num == 0) {
        // default multicast 239.255.0.1
        return HMW_RETCODE_OK;
    }

    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    if (h_locator == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "calloc hmw_locator_t failed: " << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    DDS_Long multicast_arr_length = multicast_locator_num;
    DDS_TransportMulticastMapping_t* multicast_array =
        new DDS_TransportMulticastMapping_t[multicast_arr_length];
    char* ipstr_arr[multicast_locator_num];

    for (int i = 0; i < multicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        std::string ip_str = std::string((const char*)(h_locator->address),
                                         GetStringLengthInByteArray(h_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION()
                << "multicast_locator invalid address: " << ip_str << LOG_ENDL;
            return HMW_RETCODE_BAD_PARAMETER;
        }
        ipstr_arr[i] = new char[ip_str.size() + 1]();
        memcpy(ipstr_arr, ip_str.c_str(), ip_str.size());
        multicast_array[i].addresses = ipstr_arr[i];
    }

    // r_qos->multicast_mapping.value.from_array(multicast_array, multicast_arr_length);
    DDS_TransportMulticastMappingSeq_from_array(
        &r_qos->multicast_mapping.value, multicast_array, multicast_arr_length);

    for (int i = 0; i < multicast_locator_num; i++) {
        delete ipstr_arr[i];
    }

    delete[] multicast_array;
    free(h_locator);
    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertParticipantQosFromHmwToRtidds(hmw_domain_participant_qos_t* h_qos,
                                                             DDS_DomainParticipantQos* r_qos)
{
    if (r_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Rticonnextdds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    // for async transmittion of large size data.
    // r_qos->receiver_pool.buffer_size = 65536;
    // DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
    //     "dds.transport.UDPv4.builtin.parent.message_size_max", "65530", DDS_BOOLEAN_FALSE);
    // DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
    //     "dds.transport.UDPv4.builtin.recv_socket_buffer_size", "65530", DDS_BOOLEAN_FALSE);
    // DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
    //     "dds.transport.UDPv4.builtin.send_socket_buffer_size", "65530", DDS_BOOLEAN_FALSE);

    // DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
    //     "dds.transport.shmem.builtin.parent.message_size_max", "65530", DDS_BOOLEAN_FALSE);
    // DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
    //     "dds.transport.shmem.builtin.receive_buffer_size", "65530", DDS_BOOLEAN_FALSE);
    // DDS::PropertyQosPolicyHelper::assert_property(r_qos->property,
    //     "dds.transport.shmem.builtin.received_message_count_max", "32", DDS_BOOLEAN_FALSE);

    // set max_size to infinite to dynamic allocate mem(<absolute_max_size).
    DDS::PropertyQosPolicyHelper::add_property(
        r_qos->property, "dds.builtin_type.octets.max_size", "2147483647", DDS::BOOLEAN_FALSE);

    if (h_qos == HMW_PARTICIPANT_QOS_DEFAULT) {
        return HMW_RETCODE_OK;
    }

    const char* flag = getenv("NDDS_USER_QOS_SET_FLAG");
    if (flag && strcmp(flag, "1") == 0) {
        return HMW_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (0l != seq_size) {
        DDS_Octet* data_arr = new DDS_Octet[seq_size]();
        uint8_t val;
        for (int i = 0; i < seq_size; i++) {
            val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            memcpy(data_arr + i, &val, sizeof(uint8_t));
        }
        // bool ret = r_qos->user_data.value.from_array(data_arr, seq_size);
        DDS_OctetSeq_from_array(&r_qos->user_data.value, data_arr, seq_size);
        delete[] data_arr;
    }

    r_qos->entity_factory.autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    if (h_qos->participant_name) {
        r_qos->participant_name.name = (char*)malloc(strlen(h_qos->participant_name) + 1);
        memcpy(
            r_qos->participant_name.name, h_qos->participant_name, strlen(h_qos->participant_name));
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertPublisherQosFromHmwToRtidds(hmw_publisher_qos_t* h_qos,
                                                           DDS_PublisherQos* r_qos)
{
    if (r_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Rticonnextdds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_PUBLISHER_QOS_DEFAULT) {
        return HMW_RETCODE_OK;
    }

    const char* flag = getenv("NDDS_USER_QOS_SET_FLAG");
    if (flag && strcmp(flag, "1") == 0) {
        return HMW_RETCODE_OK;
    }

    switch (h_qos->presentation.access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            r_qos->presentation.access_scope = DDS_INSTANCE_PRESENTATION_QOS;
            break;
        case HMW_TOPIC_PRESENTATION_QOS:
            r_qos->presentation.access_scope = DDS_TOPIC_PRESENTATION_QOS;
            break;
        case HMW_GROUP_PRESENTATION_QOS:
            r_qos->presentation.access_scope = DDS_GROUP_PRESENTATION_QOS;
            break;
    }
    r_qos->presentation.coherent_access = h_qos->presentation.coherent_access;
    r_qos->presentation.ordered_access = h_qos->presentation.ordered_access;

    r_qos->entity_factory.autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->group_data.value);
    if (0l != seq_size) {
        DDS_Octet* data_arr = new DDS_Octet[seq_size]();
        uint8_t val;
        for (int i = 0; i < seq_size; i++) {
            val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->group_data.value, i, &val);
            memcpy(data_arr + i, &val, sizeof(uint8_t));
        }
        // r_qos->group_data.value.from_array(data_arr, seq_size);
        DDS_OctetSeq_from_array(&r_qos->group_data.value, data_arr, seq_size);
        delete[] data_arr;
    }

    if (h_qos->partition.name.n > 0) {
        // r_qos->partition.name.from_array((const char**)h_qos->partition.name.strs,
        //                                  h_qos->partition.name.n);
        DDS_StringSeq_from_array(&r_qos->partition.name,
                                 (const char**)h_qos->partition.name.strs,
                                 h_qos->partition.name.n);
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertSubscriberQosFromHmwToRtidds(hmw_subscriber_qos_t* h_qos,
                                                            DDS_SubscriberQos* r_qos)
{
    if (r_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Rticonnextdds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_SUBSCRIBER_QOS_DEFAULT) {
        return HMW_RETCODE_OK;
    }

    const char* flag = getenv("NDDS_USER_QOS_SET_FLAG");
    if (flag && strcmp(flag, "1") == 0) {
        return HMW_RETCODE_OK;
    }

    switch (h_qos->presentation.access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            r_qos->presentation.access_scope = DDS_INSTANCE_PRESENTATION_QOS;
            break;
        case HMW_TOPIC_PRESENTATION_QOS:
            r_qos->presentation.access_scope = DDS_TOPIC_PRESENTATION_QOS;
            break;
        case HMW_GROUP_PRESENTATION_QOS:
            r_qos->presentation.access_scope = DDS_GROUP_PRESENTATION_QOS;
            break;
    }
    r_qos->presentation.coherent_access = h_qos->presentation.coherent_access;
    r_qos->presentation.ordered_access = h_qos->presentation.ordered_access;

    r_qos->entity_factory.autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->group_data.value);
    if (0l != seq_size) {
        DDS_Octet* data_arr = new DDS_Octet[seq_size]();
        uint8_t val;
        for (int i = 0; i < seq_size; i++) {
            val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->group_data.value, i, &val);
            memcpy(data_arr + i, &val, sizeof(uint8_t));
        }
        // r_qos->group_data.value.from_array(data_arr, seq_size);
        DDS_OctetSeq_from_array(&r_qos->group_data.value, data_arr, seq_size);
        delete[] data_arr;
    }

    if (h_qos->partition.name.n > 0) {
        // r_qos->partition.name.from_array((const char**)h_qos->partition.name.strs,
        //                                  h_qos->partition.name.n);
        DDS_StringSeq_from_array(&r_qos->partition.name,
                                 (const char**)h_qos->partition.name.strs,
                                 h_qos->partition.name.n);
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertTopicQosFromHmwToRtidds(hmw_topic_qos_t* h_qos, DDS_TopicQos* r_qos)
{
    if (r_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Rticonnextdds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    if (h_qos == HMW_TOPIC_QOS_DEFAULT) {
        return HMW_RETCODE_OK;
    }

    const char* flag = getenv("NDDS_USER_QOS_SET_FLAG");
    if (flag && strcmp(flag, "1") == 0) {
        return HMW_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->topic_data.value);
    if (0l != seq_size) {
        DDS_Octet* data_arr = new DDS_Octet[seq_size]();
        uint8_t val;
        for (int i = 0; i < seq_size; i++) {
            val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->topic_data.value, i, &val);
            memcpy(data_arr + i, &val, sizeof(uint8_t));
        }
        // r_qos->topic_data.value.from_array(data_arr, seq_size);
        DDS_OctetSeq_from_array(&r_qos->topic_data.value, data_arr, seq_size);
        delete[] data_arr;
    }

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            r_qos->durability.kind = DDS_VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            r_qos->durability.kind = DDS_TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            r_qos->durability.kind = DDS_TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            r_qos->durability.kind = DDS_PERSISTENT_DURABILITY_QOS;
            break;
    }

    r_qos->durability_service.service_cleanup_delay = {
        (int32_t)h_qos->durability_service.service_cleanup_delay.sec,
        (uint32_t)h_qos->durability_service.service_cleanup_delay.nanosec};

    switch (h_qos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            r_qos->durability_service.history_kind = DDS_KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            r_qos->durability_service.history_kind = DDS_KEEP_ALL_HISTORY_QOS;
            break;
    }
    r_qos->durability_service.history_depth = h_qos->durability_service.history_depth;
    r_qos->durability_service.max_samples = h_qos->durability_service.max_samples;
    r_qos->durability_service.max_instances = h_qos->durability_service.max_instances;
    r_qos->durability_service.max_samples_per_instance =
        h_qos->durability_service.max_samples_per_instance;

    r_qos->deadline.period = {(int32_t)h_qos->deadline.period.sec,
                              (uint32_t)h_qos->deadline.period.nanosec};

    r_qos->latency_budget.duration = {(int32_t)h_qos->latency_budget.duration.sec,
                                      (uint32_t)h_qos->latency_budget.duration.nanosec};

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            r_qos->liveliness.kind = DDS_AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            r_qos->liveliness.kind = DDS_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            r_qos->liveliness.kind = DDS_MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }

    r_qos->liveliness.lease_duration = {(int32_t)h_qos->liveliness.lease_duration.sec,
                                        (uint32_t)h_qos->liveliness.lease_duration.nanosec};

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            r_qos->reliability.kind = DDS_BEST_EFFORT_RELIABILITY_QOS;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            r_qos->reliability.kind = DDS_RELIABLE_RELIABILITY_QOS;
            break;
    }
    r_qos->reliability.max_blocking_time = {(int32_t)h_qos->reliability.max_blocking_time.sec,
                                            (uint32_t)h_qos->reliability.max_blocking_time.nanosec};

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            r_qos->destination_order.kind = DDS_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            r_qos->destination_order.kind = DDS_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            r_qos->history.kind = DDS_KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            r_qos->history.kind = DDS_KEEP_ALL_HISTORY_QOS;
            break;
    }
    r_qos->history.depth = h_qos->history.depth;

    r_qos->resource_limits.max_samples = h_qos->resource_limits.max_samples;
    r_qos->resource_limits.initial_samples = 1;
    r_qos->resource_limits.max_instances = h_qos->resource_limits.max_instances;
    r_qos->resource_limits.initial_instances = 1;
    r_qos->resource_limits.max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    r_qos->transport_priority.value = h_qos->transport_priority.value;

    r_qos->lifespan.duration = {(int32_t)h_qos->lifespan.duration.sec,
                                (uint32_t)h_qos->lifespan.duration.nanosec};

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            r_qos->ownership.kind = DDS_SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            r_qos->ownership.kind = DDS_EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataWriterQosFromHmwToRtidds(hmw_datawriter_qos_t* h_qos,
                                                            DDS_DataWriterQos* r_qos)
{
    if (r_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Rticonnextdds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    // for async
    r_qos->publish_mode.kind = DDS::ASYNCHRONOUS_PUBLISH_MODE_QOS;

    // for dynamic
    DDS::PropertyQosPolicyHelper::add_property(
        r_qos->property,
        "dds.data_writer.history.memory_manager.fast_pool.pool_buffer_max_size",
        "12582912",
        DDS::BOOLEAN_FALSE);

    if (h_qos == HMW_DATAWRITER_QOS_DEFAULT) {
        return HMW_RETCODE_OK;
    }

    const char* flag = getenv("NDDS_USER_QOS_SET_FLAG");
    if (flag && strcmp(flag, "1") == 0) {
        return HMW_RETCODE_OK;
    }

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            r_qos->durability.kind = DDS_VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            r_qos->durability.kind = DDS_TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            r_qos->durability.kind = DDS_TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            r_qos->durability.kind = DDS_PERSISTENT_DURABILITY_QOS;
            break;
    }

    r_qos->durability_service.service_cleanup_delay = {
        (int32_t)h_qos->durability_service.service_cleanup_delay.sec,
        (uint32_t)h_qos->durability_service.service_cleanup_delay.nanosec};
    switch (h_qos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            r_qos->durability_service.history_kind = DDS_KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            r_qos->durability_service.history_kind = DDS_KEEP_ALL_HISTORY_QOS;
            break;
    }

    r_qos->durability_service.history_depth = h_qos->durability_service.history_depth;
    r_qos->durability_service.max_samples = h_qos->durability_service.max_samples;
    r_qos->durability_service.max_instances = h_qos->durability_service.max_instances;
    r_qos->durability_service.max_samples_per_instance =
        h_qos->durability_service.max_samples_per_instance;

    r_qos->deadline.period = {(int32_t)h_qos->deadline.period.sec,
                              (uint32_t)h_qos->deadline.period.nanosec};

    r_qos->latency_budget.duration = {(int32_t)h_qos->latency_budget.duration.sec,
                                      (uint32_t)h_qos->latency_budget.duration.nanosec};

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            r_qos->liveliness.kind = DDS_AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            r_qos->liveliness.kind = DDS_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            r_qos->liveliness.kind = DDS_MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }

    r_qos->liveliness.lease_duration = {(int32_t)h_qos->liveliness.lease_duration.sec,
                                        (uint32_t)h_qos->liveliness.lease_duration.nanosec};

    switch (h_qos->reliability.kind) {
        default:
        case HMW_RELIABLE_RELIABILITY_QOS:
            r_qos->reliability.kind = DDS_RELIABLE_RELIABILITY_QOS;
            break;
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            r_qos->reliability.kind = DDS_BEST_EFFORT_RELIABILITY_QOS;
            break;
    }
    r_qos->reliability.max_blocking_time = {(int32_t)h_qos->reliability.max_blocking_time.sec,
                                            (uint32_t)h_qos->reliability.max_blocking_time.nanosec};

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            r_qos->destination_order.kind = DDS_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            r_qos->destination_order.kind = DDS_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            r_qos->history.kind = DDS_KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            r_qos->history.kind = DDS_KEEP_ALL_HISTORY_QOS;
            break;
    }
    r_qos->history.depth = h_qos->history.depth;

    r_qos->resource_limits.max_samples = h_qos->resource_limits.max_samples;
    r_qos->resource_limits.initial_samples = 1;
    r_qos->resource_limits.max_instances = h_qos->resource_limits.max_instances;
    r_qos->resource_limits.initial_instances = 1;
    r_qos->resource_limits.max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    r_qos->transport_priority.value = h_qos->transport_priority.value;

    r_qos->lifespan.duration = {(int32_t)h_qos->lifespan.duration.sec,
                                (uint32_t)h_qos->lifespan.duration.nanosec};

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (seq_size > 0) {
        DDS_Octet* data_arr = new DDS_Octet[seq_size]();
        uint8_t val;
        for (int i = 0; i < seq_size; i++) {
            val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            memcpy(data_arr + i, &val, sizeof(uint8_t));
        }
        // r_qos->user_data.value.from_array(data_arr, seq_size);
        DDS_OctetSeq_from_array(&r_qos->user_data.value, data_arr, seq_size);
        delete[] data_arr;
    }

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            r_qos->ownership.kind = DDS_SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            r_qos->ownership.kind = DDS_EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    r_qos->ownership_strength.value = h_qos->ownership_strength.value;

    r_qos->writer_data_lifecycle.autodispose_unregistered_instances =
        h_qos->writer_data_lifecycle.autodispose_unregistered_instances;

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataReaderQosFromHmwToRtidds(hmw_datareader_qos_t* h_qos,
                                                            DDS_DataReaderQos* r_qos)
{
    if (r_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Rticonnextdds qos is NULL" << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    // for dynamic.
    r_qos->reader_resource_limits.dynamically_allocate_fragmented_samples = DDS::BOOLEAN_TRUE;
    DDS::PropertyQosPolicyHelper::add_property(
        r_qos->property,
        "dds.data_reader.history.memory_manager.fast_pool.pool_buffer_max_size",
        "12582912",
        DDS::BOOLEAN_FALSE);

    if (h_qos == HMW_DATAREADER_QOS_DEFAULT) {
        return HMW_RETCODE_OK;
    }

    const char* flag = getenv("NDDS_USER_QOS_SET_FLAG");
    if (flag && strcmp(flag, "1") == 0) {
        return HMW_RETCODE_OK;
    }

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            r_qos->durability.kind = DDS_VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            r_qos->durability.kind = DDS_TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            r_qos->durability.kind = DDS_TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            r_qos->durability.kind = DDS_PERSISTENT_DURABILITY_QOS;
            break;
    }

    r_qos->deadline.period = {(int32_t)h_qos->deadline.period.sec,
                              (uint32_t)h_qos->deadline.period.nanosec};

    r_qos->latency_budget.duration = {(int32_t)h_qos->latency_budget.duration.sec,
                                      (uint32_t)h_qos->latency_budget.duration.nanosec};

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            r_qos->liveliness.kind = DDS_AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            r_qos->liveliness.kind = DDS_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            r_qos->liveliness.kind = DDS_MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    r_qos->liveliness.lease_duration = {(int32_t)h_qos->liveliness.lease_duration.sec,
                                        (uint32_t)h_qos->liveliness.lease_duration.nanosec};

    switch (h_qos->reliability.kind) {
        default:
        case HMW_RELIABLE_RELIABILITY_QOS:
            r_qos->reliability.kind = DDS_RELIABLE_RELIABILITY_QOS;
            break;
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            r_qos->reliability.kind = DDS_BEST_EFFORT_RELIABILITY_QOS;
            break;
    }
    r_qos->reliability.max_blocking_time = {(int32_t)h_qos->reliability.max_blocking_time.sec,
                                            (uint32_t)h_qos->reliability.max_blocking_time.nanosec};

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            r_qos->destination_order.kind = DDS_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            r_qos->destination_order.kind = DDS_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            r_qos->history.kind = DDS_KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            r_qos->history.kind = DDS_KEEP_ALL_HISTORY_QOS;
            break;
    }
    r_qos->history.depth = h_qos->history.depth;

    r_qos->resource_limits.max_samples = h_qos->resource_limits.max_samples;
    r_qos->resource_limits.initial_samples = 1;
    r_qos->resource_limits.max_instances = h_qos->resource_limits.max_instances;
    r_qos->resource_limits.initial_instances = 1;
    r_qos->resource_limits.max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (seq_size > 0) {
        DDS_Octet* data_arr = new DDS_Octet[seq_size]();
        uint8_t val;
        for (int i = 0; i < seq_size; i++) {
            val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            memcpy(data_arr + i, &val, sizeof(uint8_t));
        }
        // r_qos->user_data.value.from_array(data_arr, seq_size);
        DDS_OctetSeq_from_array(&r_qos->user_data.value, data_arr, seq_size);
        delete[] data_arr;
    }

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            r_qos->ownership.kind = DDS_SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            r_qos->ownership.kind = DDS_EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    r_qos->time_based_filter.minimum_separation = {
        (int32_t)h_qos->time_based_filter.minimum_separation.sec,
        (uint32_t)h_qos->time_based_filter.minimum_separation.nanosec};

    r_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay = {
        (int32_t)h_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.sec,
        (uint32_t)h_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec};

    r_qos->reader_data_lifecycle.autopurge_disposed_samples_delay = {
        (int32_t)h_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.sec,
        (uint32_t)h_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec};

    return HMW_RETCODE_OK;
}
