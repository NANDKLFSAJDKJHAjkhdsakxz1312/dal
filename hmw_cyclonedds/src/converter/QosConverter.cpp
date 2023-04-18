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

#include "arpa/inet.h"
#include "hmw_cyclonedds/converter/QosConverter.hpp"
#include "hmw_cyclonedds/converter/LocatorKindConverter.hpp"
#include "hmw_cyclonedds/utils/StringUtils.hpp"
#include "hmw_cyclonedds/utils/log.hpp"

extern std::string cyclonedds_profile_path;

#define NANSEC_FACTOR 1000000000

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

hmw_ret_t QosConverter::SetMulticastLocatorsToCycloneddsParticipantQos(SEQUENCE_BASE* seq,
                                                                    nn_locators_t* c_cast)
{
    ddsi_locator_t c_locator = {0};

    uint32_t multicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);
    if (multicast_locator_num == 0) {
        int ip_num[4] = {239, 255, 0, 1};
        memcpy(&c_locator.address, ip_num, 16);
        c_locator.kind = NN_LOCATOR_KIND_UDPv4;
        c_locator.port = NN_LOCATOR_PORT_INVALID;
        // how to add it into multicast list?
        c_cast->first->loc = c_locator;
        return HMW_RETCODE_OK;
    }

    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    for (int i = 0; i < multicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        c_locator.kind = LocatorKindConverter::GetInstance()->ConvertLocatorkindFromHmwToCyclonedds(
            (*h_locator).kind);

        auto ip_str = std::string((const char*)(h_locator->address),
                                  GetStringLengthInByteArray(h_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION() << "multicast_locator invalid address: " << LOG_ENDL;
            return HMW_RETCODE_BAD_PARAMETER;
        }

        int ip_num[4] = {0};
        for (int i = 0; i < 4; i++) {
            ip_num[i] = std::atoi(ips[i].c_str());
        }
        memcpy(&c_locator.address, ip_num, 16);
        c_locator.kind = NN_LOCATOR_KIND_UDPv4;
        c_locator.port = NN_LOCATOR_PORT_INVALID;
        c_cast->first->loc = c_locator;
    }
    free(h_locator);

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::SetUnicastLocatorsToCycloneddsParticipantQos(SEQUENCE_BASE* seq,
                                                                    nn_locators_t* c_cast)
{
    ddsi_locator_t c_locator;
    uint32_t unicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);

    if (unicast_locator_num == 0)
        return HMW_RETCODE_OK;

    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    for (int i = 0; i < unicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        c_locator.kind = LocatorKindConverter::GetInstance()->ConvertLocatorkindFromHmwToCyclonedds(
            h_locator->kind);

        auto ip_str = std::string((const char*)(h_locator->address),
                                  GetStringLengthInByteArray(h_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION() << "unicast_locator invalid address: " << LOG_ENDL;
            return HMW_RETCODE_BAD_PARAMETER;
        }

        int ip_num[4] = {0};
        for (int i = 0; i < 4; i++) {
            ip_num[i] = std::atoi(ips[i].c_str());
        }
        memcpy(&c_locator.address, ip_num, 16);
        c_locator.kind = NN_LOCATOR_KIND_UDPv4;
        c_locator.port = NN_LOCATOR_PORT_INVALID;
        c_cast->first->loc = c_locator;
    }
    free(h_locator);

    return HMW_RETCODE_OK;
}

void QosConverter::AddUnicastLocatorsToWhiteList(SEQUENCE_BASE* seq, dds_qos_t* c_qos)
{

}

void QosConverter::LoadFlowControlProfilesFromPathToParticipantQos(dds_qos_t* c_qos)
{

}

hmw_ret_t QosConverter::ConvertParticipantQosFromHmwToCyclonedds(hmw_domain_participant_qos_t* h_qos,
                                                              dds_qos_t* c_qos)
{
    if (h_qos == HMW_PARTICIPANT_QOS_DEFAULT) {
        dds_qos_t *default_qos = dds_create_qos();
        *c_qos = *default_qos;
        dds_delete_qos(default_qos);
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

    // if (HMW_RETCODE_OK !=
    //     SetMulticastLocatorsToCycloneddsParticipantQos(&h_qos->multicast_locator_seq, c_qos)) {
    //     return HMW_RETCODE_BAD_PARAMETER;
    // }

    // if (HMW_RETCODE_OK !=
    //     SetUnicastLocatorsToCycloneddsParticipantQos(&h_qos->unicast_locator_seq, c_qos)) {
    //     return HMW_RETCODE_BAD_PARAMETER;
    // }

    // AddUnicastLocatorsToWhiteList(&h_qos->unicast_locator_seq, c_qos);

    // LoadFlowControlProfilesFromPathToParticipantQos(c_qos);

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertPublisherQosFromHmwToCyclonedds(hmw_publisher_qos_t* h_qos,
                                                            dds_qos_t* c_qos)
{
    if (h_qos == HMW_PUBLISHER_QOS_DEFAULT) {
        *c_qos = ddsi_default_qos_publisher_subscriber;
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

    // ! TODO: hmw_partition_qos_policy_t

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

    c_qos->entity_factory.autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertSubscriberQosFromHmwToCyclonedds(hmw_subscriber_qos_t* h_qos,
                                                            dds_qos_t* c_qos)
{
    if (h_qos == HMW_SUBSCRIBER_QOS_DEFAULT) {
        *c_qos = ddsi_default_qos_publisher_subscriber;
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

    // ! TODO: hmw_partition_qos_policy_t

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

    c_qos->entity_factory.autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertTopicQosFromHmwToCyclonedds(hmw_topic_qos_t* h_qos, dds_qos_t* c_qos)
{
    if (h_qos == HMW_TOPIC_QOS_DEFAULT) {
        *c_qos = ddsi_default_qos_topic;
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

    c_qos->durability_service.service_cleanup_delay = uint64_t(h_qos->durability_service.service_cleanup_delay.sec) 
        * NANSEC_FACTOR + h_qos->durability_service.service_cleanup_delay.nanosec;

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

    c_qos->deadline.deadline = uint64_t(h_qos->deadline.period.sec) * NANSEC_FACTOR + h_qos->deadline.period.nanosec;

    c_qos->latency_budget.duration = uint64_t(h_qos->latency_budget.duration.sec) 
        * NANSEC_FACTOR + h_qos->latency_budget.duration.nanosec;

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

    c_qos->liveliness.lease_duration = uint64_t(h_qos->liveliness.lease_duration.sec) 
        * NANSEC_FACTOR + h_qos->liveliness.lease_duration.nanosec;

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_BEST_EFFORT;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_RELIABLE;
            break;
    }
    c_qos->reliability.max_blocking_time = uint64_t(h_qos->reliability.max_blocking_time.sec)
        * NANSEC_FACTOR + h_qos->reliability.max_blocking_time.nanosec;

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

    c_qos->lifespan.duration = uint64_t(h_qos->lifespan.duration.sec) 
        * NANSEC_FACTOR + h_qos->lifespan.duration.nanosec;

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            c_qos->ownership.kind = DDS_OWNERSHIP_SHARED;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            c_qos->ownership.kind = DDS_OWNERSHIP_EXCLUSIVE;
            break;
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataWriterQosFromHmwToCyclonedds(hmw_datawriter_qos_t* h_qos,
                                                             dds_qos_t* c_qos)
{
    if (h_qos == HMW_DATAWRITER_QOS_DEFAULT) {
        *c_qos = ddsi_default_qos_writer;
        return HMW_RETCODE_OK;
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

    c_qos->durability_service.service_cleanup_delay = uint64_t(h_qos->durability_service.service_cleanup_delay.sec)
        * NANSEC_FACTOR + h_qos->durability_service.service_cleanup_delay.nanosec;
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

    c_qos->deadline.deadline = uint64_t(h_qos->deadline.period.sec) 
        * NANSEC_FACTOR + h_qos->deadline.period.nanosec;

    c_qos->latency_budget.duration = uint64_t(h_qos->latency_budget.duration.sec)
        * NANSEC_FACTOR + h_qos->latency_budget.duration.nanosec;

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
    c_qos->liveliness.lease_duration = uint64_t(h_qos->liveliness.lease_duration.sec)
        * NANSEC_FACTOR + h_qos->liveliness.lease_duration.nanosec;

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_BEST_EFFORT;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_RELIABLE;
            break;
    }
    c_qos->reliability.max_blocking_time = uint64_t(h_qos->reliability.max_blocking_time.sec)
        * NANSEC_FACTOR + h_qos->reliability.max_blocking_time.nanosec;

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

    c_qos->lifespan.duration = uint64_t(h_qos->lifespan.duration.sec)
        * NANSEC_FACTOR + h_qos->lifespan.duration.nanosec;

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
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataReaderQosFromHmwToCyclonedds(hmw_datareader_qos_t* h_qos,
                                                             dds_qos_t* c_qos)
{
    if (h_qos == HMW_DATAREADER_QOS_DEFAULT) {
        *c_qos = ddsi_default_qos_reader;
        return HMW_RETCODE_OK;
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

    c_qos->deadline.deadline = uint64_t(h_qos->deadline.period.sec) 
        * NANSEC_FACTOR + h_qos->deadline.period.nanosec;

    c_qos->latency_budget.duration = uint64_t(h_qos->latency_budget.duration.sec) 
        * NANSEC_FACTOR + h_qos->latency_budget.duration.nanosec;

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
    c_qos->liveliness.lease_duration = uint64_t(h_qos->liveliness.lease_duration.sec)
        * NANSEC_FACTOR + h_qos->liveliness.lease_duration.nanosec;

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_BEST_EFFORT;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            c_qos->reliability.kind = DDS_RELIABILITY_RELIABLE;
            break;
    }
    c_qos->reliability.max_blocking_time = uint64_t(h_qos->reliability.max_blocking_time.sec)
        * NANSEC_FACTOR + h_qos->reliability.max_blocking_time.nanosec;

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
    if (0l != seq_size) {
        c_qos->user_data.length = seq_size;
        c_qos->user_data.value = (uint8_t *)malloc(c_qos->user_data.length);
        for (int i = 0; i < seq_size; i++) {
            uint8_t val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            memcpy(c_qos->user_data.value + i, &val, sizeof(uint8_t));
        }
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

    c_qos->time_based_filter.minimum_separation = 
        uint64_t(h_qos->time_based_filter.minimum_separation.sec) * NANSEC_FACTOR 
        + h_qos->time_based_filter.minimum_separation.nanosec;

    c_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay = 
        uint64_t(h_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.sec) * NANSEC_FACTOR 
        + h_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec;
    
    c_qos->reader_data_lifecycle.autopurge_disposed_samples_delay =
        uint64_t(h_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.sec) * NANSEC_FACTOR
        + h_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec;

    return HMW_RETCODE_OK;
}