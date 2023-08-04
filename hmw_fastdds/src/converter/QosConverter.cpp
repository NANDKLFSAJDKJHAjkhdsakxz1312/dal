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

#include <tinyxml2.h>

#include "hmw_fastdds/converter/QosConverter.hpp"
#include "hmw_fastdds/converter/LocatorKindConverter.hpp"
#include "hmw_fastdds/utils/StringUtils.hpp"
#include "hmw_fastdds/utils/log.hpp"
#include "hmw_fastdds/config_manager/ConfigManager.hpp"

#include <fastdds/rtps/transport/UDPv4TransportDescriptor.h>
#ifndef __QNXNTO__
#    include <fastdds/rtps/transport/shared_mem/SharedMemTransportDescriptor.h>
#endif

using namespace tinyxml2;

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

hmw_ret_t QosConverter::SetMulticastLocatorsToFastddsParticipantQos(SEQUENCE_BASE* seq,
                                                                    DomainParticipantQos* f_qos)
{
    eprosima::fastrtps::rtps::Locator_t f_locator;
    uint32_t multicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);

    if (multicast_locator_num == 0) {
        eprosima::fastrtps::rtps::IPLocator::setIPv4(f_locator, "239.255.0.1");
        f_qos->wire_protocol().builtin.metatrafficMulticastLocatorList.push_back(f_locator);
        return HMW_RETCODE_OK;
    }

    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    for (int i = 0; i < multicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        f_locator.kind = LocatorKindConverter::GetInstance()->ConvertLocatorkindFromHmwToFastdds(
            (*h_locator).kind);

        auto ip_str = std::string((const char*)(h_locator->address),
                                  GetStringLengthInByteArray(h_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION() << "multicast_locator invalid address: " << LOG_ENDL;
            return HMW_RETCODE_BAD_PARAMETER;
        }

        eprosima::fastrtps::rtps::IPLocator::setIPv4(f_locator,
                                                     (octet)std::stoi(ips.at(0)),
                                                     (octet)std::stoi(ips.at(1)),
                                                     (octet)std::stoi(ips.at(2)),
                                                     (octet)std::stoi(ips.at(3)));
        f_qos->wire_protocol().builtin.metatrafficMulticastLocatorList.push_back(f_locator);
    }
    free(h_locator);

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::SetUnicastLocatorsToFastddsParticipantQos(SEQUENCE_BASE* seq,
                                                                  DomainParticipantQos* f_qos)
{
    eprosima::fastrtps::rtps::Locator_t f_locator;
    uint32_t unicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);

    if (unicast_locator_num == 0)
        return HMW_RETCODE_OK;

    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    for (int i = 0; i < unicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        f_locator.kind = LocatorKindConverter::GetInstance()->ConvertLocatorkindFromHmwToFastdds(
            h_locator->kind);

        auto ip_str = std::string((const char*)(h_locator->address),
                                  GetStringLengthInByteArray(h_locator->address));
        auto ips = Split(ip_str, '.');
        if (ips.size() != 4) {
            LOG_ERROR_WITH_LOCATION() << "unicast_locator invalid address: " << LOG_ENDL;
            return HMW_RETCODE_BAD_PARAMETER;
        }

        eprosima::fastrtps::rtps::IPLocator::setIPv4(f_locator,
                                                     (octet)std::stoi(ips.at(0)),
                                                     (octet)std::stoi(ips.at(1)),
                                                     (octet)std::stoi(ips.at(2)),
                                                     (octet)std::stoi(ips.at(3)));
        f_qos->wire_protocol().default_unicast_locator_list.push_back(f_locator);
        f_qos->wire_protocol().builtin.metatrafficUnicastLocatorList.push_back(f_locator);
    }
    free(h_locator);

    return HMW_RETCODE_OK;
}

void QosConverter::AddUnicastLocatorsToWhiteList(SEQUENCE_BASE* seq, DomainParticipantQos* f_qos)
{
    uint32_t unicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);
    if (unicast_locator_num == 0)
        return;

    hmw_locator_t* h_locator = (hmw_locator_t*)calloc(sizeof(hmw_locator_t), 1);
    for (int i = 0; i < unicast_locator_num; i++) {
        memset(h_locator, 0, sizeof(hmw_locator_t));
        GET_ELEMENT_SEQUENCE(hmw_locator_t, seq, i, h_locator);
        auto ip_str = std::string((const char*)(h_locator->address),
                                  GetStringLengthInByteArray(h_locator->address));
        std::shared_ptr<eprosima::fastdds::rtps::UDPv4TransportDescriptor> udp_transport =
            std::make_shared<eprosima::fastdds::rtps::UDPv4TransportDescriptor>();
        udp_transport->interfaceWhiteList.push_back(ip_str);
        f_qos->transport().user_transports.push_back(udp_transport);
    }
#ifndef __QNXNTO__
    auto shm_transport = std::make_shared<eprosima::fastdds::rtps::SharedMemTransportDescriptor>();
    f_qos->transport().user_transports.push_back(shm_transport);
#endif
}

inline std::string GetFlowControlProfilePathFromFastddsProfilePath(const std::string& path)
{
    if (path.empty())
        return "";

    uint32_t r_idx = 0;
    if ((r_idx = path.rfind('/', path.length())) == std::string::npos) {
        return "fastdds_flowcontroller_profiles.xml";
    }

    return path.substr(0, r_idx + 1).append("fastdds_flowcontroller_profiles.xml");
}

void QosConverter::LoadFlowControlProfilesFromPathToParticipantQos(DomainParticipantQos* f_qos)
{
    auto flowcontrol_profiles_path =
        GetFlowControlProfilePathFromFastddsProfilePath(ConfigManager::GetInstance()->getFastddsProfilePath());

    if (flowcontrol_profiles_path.empty())
        return;

    XMLDocument doc;
    XMLError xml_ret;
    try {
        xml_ret = doc.LoadFile(flowcontrol_profiles_path.c_str());
    }
    catch (...) {
        LOG_ERROR_WITH_LOCATION() << "Error loading flowcontrol XML file" << LOG_ENDL;
        return;
    }

    auto flow_control = std::make_shared<eprosima::fastdds::rtps::FlowControllerDescriptor>();

    if (xml_ret != XML_SUCCESS) {
        LOG_ERROR_WITH_LOCATION() << "Error loading flowcontrol XML file" << LOG_ENDL;
    }

    is_flow_controller_profiles_exist = true;

    auto root = doc.RootElement();
    if (!root)
        return;

    auto name_elem = root->FirstChildElement("name");
    if (name_elem) {
        flow_controller_name = std::string(name_elem->GetText());
        flow_control->name = flow_controller_name.c_str();
    }

    auto scheduler_elem = root->FirstChildElement("scheduler");
    if (scheduler_elem) {
        auto scheduler = std::string(scheduler_elem->GetText());
        if (scheduler.compare("ROUND_ROBIN") == 0) {
            flow_control->scheduler =
                eprosima::fastdds::rtps::FlowControllerSchedulerPolicy::ROUND_ROBIN;
        }
        else if (scheduler.compare("HIGH_PRIORITY") == 0) {
            flow_control->scheduler =
                eprosima::fastdds::rtps::FlowControllerSchedulerPolicy::HIGH_PRIORITY;
        }
        else if (scheduler.compare("PRIORITY_WITH_RESERVATION") == 0) {
            flow_control->scheduler =
                eprosima::fastdds::rtps::FlowControllerSchedulerPolicy::PRIORITY_WITH_RESERVATION;
        }
        else {
            flow_control->scheduler = eprosima::fastdds::rtps::FlowControllerSchedulerPolicy::FIFO;
        }
    }

    auto max_bytes_elem = root->FirstChildElement("max_bytes_per_period");
    if (max_bytes_elem) {
        flow_control->max_bytes_per_period = max_bytes_elem->IntText();
    }

    auto period_elem = root->FirstChildElement("period_ms");
    if (period_elem) {
        flow_control->period_ms = period_elem->IntText();
    }

    f_qos->flow_controllers().push_back(flow_control);
}

hmw_ret_t QosConverter::ConvertParticipantQosFromHmwToFastdds(hmw_domain_participant_qos_t* h_qos,
                                                              DomainParticipantQos* f_qos)
{
    if (h_qos == HMW_PARTICIPANT_QOS_DEFAULT) {
        (*f_qos) = PARTICIPANT_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            vec.push_back(val);
        }
        f_qos->user_data().data_vec(vec);
    }

    f_qos->entity_factory(h_qos->entity_factory.autoenable_created_entities);

    if (h_qos->participant_name) {
        f_qos->name(std::string(h_qos->participant_name));
    }

    f_qos->transport().use_builtin_transports = false;

    if (HMW_RETCODE_OK !=
        SetMulticastLocatorsToFastddsParticipantQos(&h_qos->multicast_locator_seq, f_qos)) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    if (HMW_RETCODE_OK !=
        SetUnicastLocatorsToFastddsParticipantQos(&h_qos->unicast_locator_seq, f_qos)) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    AddUnicastLocatorsToWhiteList(&h_qos->unicast_locator_seq, f_qos);

    LoadFlowControlProfilesFromPathToParticipantQos(f_qos);

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertPublisherQosFromHmwToFastdds(hmw_publisher_qos_t* h_qos,
                                                            PublisherQos* f_qos)
{
    if (h_qos == HMW_PUBLISHER_QOS_DEFAULT) {
        (*f_qos) = PUBLISHER_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    switch (h_qos->presentation.access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            f_qos->presentation().access_scope = INSTANCE_PRESENTATION_QOS;
            break;
        case HMW_TOPIC_PRESENTATION_QOS:
            f_qos->presentation().access_scope = TOPIC_PRESENTATION_QOS;
            break;
        case HMW_GROUP_PRESENTATION_QOS:
            f_qos->presentation().access_scope = GROUP_PRESENTATION_QOS;
            break;
    }
    f_qos->presentation().coherent_access = h_qos->presentation.coherent_access;
    f_qos->presentation().ordered_access = h_qos->presentation.ordered_access;

    // ! TODO: hmw_partition_qos_policy_t

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->group_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->group_data.value, i, &val);
            vec.push_back(val);
        }
        f_qos->group_data().data_vec(vec);
    }

    f_qos->entity_factory().autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertSubscriberQosFromHmwToFastdds(hmw_subscriber_qos_t* h_qos,
                                                             SubscriberQos* f_qos)
{
    if (h_qos == HMW_SUBSCRIBER_QOS_DEFAULT) {
        (*f_qos) = SUBSCRIBER_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    switch (h_qos->presentation.access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            f_qos->presentation().access_scope = INSTANCE_PRESENTATION_QOS;
            break;
        case HMW_TOPIC_PRESENTATION_QOS:
            f_qos->presentation().access_scope = TOPIC_PRESENTATION_QOS;
            break;
        case HMW_GROUP_PRESENTATION_QOS:
            f_qos->presentation().access_scope = GROUP_PRESENTATION_QOS;
            break;
    }
    f_qos->presentation().coherent_access = h_qos->presentation.coherent_access;
    f_qos->presentation().ordered_access = h_qos->presentation.ordered_access;

    // ! TODO: hmw_partition_qos_policy_t

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->group_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->group_data.value, i, &val);
            vec.push_back(val);
        }
        f_qos->group_data().data_vec(vec);
    }

    f_qos->entity_factory().autoenable_created_entities =
        h_qos->entity_factory.autoenable_created_entities;

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertTopicQosFromHmwToFastdds(hmw_topic_qos_t* h_qos, TopicQos* f_qos)
{
    if (h_qos == HMW_TOPIC_QOS_DEFAULT) {
        (*f_qos) = TOPIC_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->topic_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->topic_data.value, i, &val);
            vec.push_back(val);
        }
        f_qos->topic_data().data_vec(vec);
    }

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            f_qos->durability().kind = VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            f_qos->durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            f_qos->durability().kind = TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            f_qos->durability().kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    f_qos->durability_service().service_cleanup_delay.seconds =
        h_qos->durability_service.service_cleanup_delay.sec;
    f_qos->durability_service().service_cleanup_delay.nanosec =
        h_qos->durability_service.service_cleanup_delay.nanosec;
    switch (h_qos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            f_qos->durability_service().history_kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            f_qos->durability_service().history_kind = KEEP_ALL_HISTORY_QOS;
            break;
    }
    f_qos->durability_service().history_depth = h_qos->durability_service.history_depth;
    f_qos->durability_service().max_samples = h_qos->durability_service.max_samples;
    f_qos->durability_service().max_instances = h_qos->durability_service.max_instances;
    f_qos->durability_service().max_samples_per_instance =
        h_qos->durability_service.max_samples_per_instance;

    f_qos->deadline().period.seconds = h_qos->deadline.period.sec;
    f_qos->deadline().period.nanosec = h_qos->deadline.period.nanosec;

    f_qos->latency_budget().duration.seconds = h_qos->latency_budget.duration.sec;
    f_qos->latency_budget().duration.nanosec = h_qos->latency_budget.duration.nanosec;

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            f_qos->liveliness().kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            f_qos->liveliness().kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            f_qos->liveliness().kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    f_qos->liveliness().lease_duration.seconds = h_qos->liveliness.lease_duration.sec;
    f_qos->liveliness().lease_duration.nanosec = h_qos->liveliness.lease_duration.nanosec;

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            f_qos->reliability().kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            f_qos->reliability().kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    f_qos->reliability().max_blocking_time.seconds = h_qos->reliability.max_blocking_time.sec;
    f_qos->reliability().max_blocking_time.nanosec = h_qos->reliability.max_blocking_time.nanosec;

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            f_qos->destination_order().kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            f_qos->destination_order().kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            f_qos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            f_qos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    f_qos->history().depth = h_qos->history.depth;

    f_qos->resource_limits().max_samples = h_qos->resource_limits.max_samples;
    f_qos->resource_limits().max_instances = h_qos->resource_limits.max_instances;
    f_qos->resource_limits().max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    f_qos->transport_priority().value = h_qos->transport_priority.value;

    f_qos->lifespan().duration.seconds = h_qos->lifespan.duration.sec;
    f_qos->lifespan().duration.nanosec = h_qos->lifespan.duration.nanosec;

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            f_qos->ownership().kind = SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            f_qos->ownership().kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataWriterQosFromHmwToFastdds(hmw_datawriter_qos_t* h_qos,
                                                             DataWriterQos* f_qos)
{
    if (h_qos == HMW_DATAWRITER_QOS_DEFAULT) {
        (*f_qos) = DATAWRITER_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            f_qos->durability().kind = VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            f_qos->durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            f_qos->durability().kind = TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            f_qos->durability().kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    f_qos->durability_service().service_cleanup_delay.seconds =
        h_qos->durability_service.service_cleanup_delay.sec;
    f_qos->durability_service().service_cleanup_delay.nanosec =
        h_qos->durability_service.service_cleanup_delay.nanosec;
    switch (h_qos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            f_qos->durability_service().history_kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            f_qos->durability_service().history_kind = KEEP_ALL_HISTORY_QOS;
            break;
    }
    f_qos->durability_service().history_depth = h_qos->durability_service.history_depth;
    f_qos->durability_service().max_samples = h_qos->durability_service.max_samples;
    f_qos->durability_service().max_instances = h_qos->durability_service.max_instances;
    f_qos->durability_service().max_samples_per_instance =
        h_qos->durability_service.max_samples_per_instance;

    f_qos->deadline().period.seconds = h_qos->deadline.period.sec;
    f_qos->deadline().period.nanosec = h_qos->deadline.period.nanosec;

    f_qos->latency_budget().duration.seconds = h_qos->latency_budget.duration.sec;
    f_qos->latency_budget().duration.nanosec = h_qos->latency_budget.duration.nanosec;

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            f_qos->liveliness().kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            f_qos->liveliness().kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            f_qos->liveliness().kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    f_qos->liveliness().lease_duration.seconds = h_qos->liveliness.lease_duration.sec;
    f_qos->liveliness().lease_duration.nanosec = h_qos->liveliness.lease_duration.nanosec;

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            f_qos->reliability().kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            f_qos->reliability().kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    f_qos->reliability().max_blocking_time.seconds = h_qos->reliability.max_blocking_time.sec;
    f_qos->reliability().max_blocking_time.nanosec = h_qos->reliability.max_blocking_time.nanosec;

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            f_qos->destination_order().kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            f_qos->destination_order().kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            f_qos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            f_qos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    f_qos->history().depth = h_qos->history.depth;

    f_qos->resource_limits().max_samples = h_qos->resource_limits.max_samples;
    f_qos->resource_limits().max_instances = h_qos->resource_limits.max_instances;
    f_qos->resource_limits().max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    f_qos->transport_priority().value = h_qos->transport_priority.value;

    f_qos->lifespan().duration.seconds = h_qos->lifespan.duration.sec;
    f_qos->lifespan().duration.nanosec = h_qos->lifespan.duration.nanosec;

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            vec.push_back(val);
        }
        f_qos->user_data().data_vec(vec);
    }

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            f_qos->ownership().kind = SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            f_qos->ownership().kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    f_qos->ownership_strength().value = h_qos->ownership_strength.value;

    f_qos->writer_data_lifecycle().autodispose_unregistered_instances =
        h_qos->writer_data_lifecycle.autodispose_unregistered_instances;

    // flow controller
    if (is_flow_controller_profiles_exist && !flow_controller_name.empty()) {
        f_qos->publish_mode().flow_controller_name = flow_controller_name.c_str();
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataReaderQosFromHmwToFastdds(hmw_datareader_qos_t* h_qos,
                                                             DataReaderQos* f_qos)
{
    if (h_qos == HMW_DATAREADER_QOS_DEFAULT) {
        (*f_qos) = DATAREADER_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    switch (h_qos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            f_qos->durability().kind = VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            f_qos->durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            f_qos->durability().kind = TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            f_qos->durability().kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    f_qos->deadline().period.seconds = h_qos->deadline.period.sec;
    f_qos->deadline().period.nanosec = h_qos->deadline.period.nanosec;

    f_qos->latency_budget().duration.seconds = h_qos->latency_budget.duration.sec;
    f_qos->latency_budget().duration.nanosec = h_qos->latency_budget.duration.nanosec;

    switch (h_qos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            f_qos->liveliness().kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            f_qos->liveliness().kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            f_qos->liveliness().kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    f_qos->liveliness().lease_duration.seconds = h_qos->liveliness.lease_duration.sec;
    f_qos->liveliness().lease_duration.nanosec = h_qos->liveliness.lease_duration.nanosec;

    switch (h_qos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            f_qos->reliability().kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            f_qos->reliability().kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    f_qos->reliability().max_blocking_time.seconds = h_qos->reliability.max_blocking_time.sec;
    f_qos->reliability().max_blocking_time.nanosec = h_qos->reliability.max_blocking_time.nanosec;

    switch (h_qos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            f_qos->destination_order().kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            f_qos->destination_order().kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (h_qos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            f_qos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            f_qos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    f_qos->history().depth = h_qos->history.depth;

    f_qos->resource_limits().max_samples = h_qos->resource_limits.max_samples;
    f_qos->resource_limits().max_instances = h_qos->resource_limits.max_instances;
    f_qos->resource_limits().max_samples_per_instance =
        h_qos->resource_limits.max_samples_per_instance;

    int seq_size = SIZE_SEQUENCE(octet, &h_qos->user_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &h_qos->user_data.value, i, &val);
            vec.push_back(val);
        }
        f_qos->user_data().data_vec(vec);
    }

    switch (h_qos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            f_qos->ownership().kind = SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            f_qos->ownership().kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    f_qos->time_based_filter().minimum_separation.seconds =
        h_qos->time_based_filter.minimum_separation.sec;
    f_qos->time_based_filter().minimum_separation.nanosec =
        h_qos->time_based_filter.minimum_separation.nanosec;

    f_qos->reader_data_lifecycle().autopurge_no_writer_samples_delay.seconds =
        h_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.sec;
    f_qos->reader_data_lifecycle().autopurge_no_writer_samples_delay.nanosec =
        h_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec;
    f_qos->reader_data_lifecycle().autopurge_disposed_samples_delay.seconds =
        h_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.sec;
    f_qos->reader_data_lifecycle().autopurge_disposed_samples_delay.nanosec =
        h_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec;

    return HMW_RETCODE_OK;
}