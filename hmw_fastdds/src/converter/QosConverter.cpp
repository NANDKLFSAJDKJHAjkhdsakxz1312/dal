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

#include <fastdds/rtps/transport/UDPv4TransportDescriptor.h>
#ifndef __QNXNTO__
#    include <fastdds/rtps/transport/shared_mem/SharedMemTransportDescriptor.h>
#endif

using namespace tinyxml2;

extern std::string fastdds_profile_path;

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
                                                                    DomainParticipantQos* fqos)
{
    eprosima::fastrtps::rtps::Locator_t f_locator;
    uint32_t multicast_locator_num = SIZE_SEQUENCE(hmw_locator_t, seq);

    if (multicast_locator_num == 0) {
        eprosima::fastrtps::rtps::IPLocator::setIPv4(f_locator, "239.255.0.1");
        fqos->wire_protocol().builtin.metatrafficMulticastLocatorList.push_back(f_locator);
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
        fqos->wire_protocol().builtin.metatrafficMulticastLocatorList.push_back(f_locator);
    }
    free(h_locator);

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::SetUnicastLocatorsToFastddsParticipantQos(SEQUENCE_BASE* seq,
                                                                  DomainParticipantQos* fqos)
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
        fqos->wire_protocol().default_unicast_locator_list.push_back(f_locator);
        fqos->wire_protocol().builtin.metatrafficUnicastLocatorList.push_back(f_locator);
    }
    free(h_locator);

    return HMW_RETCODE_OK;
}

void QosConverter::AddUnicastLocatorsToWhiteList(SEQUENCE_BASE* seq, DomainParticipantQos* fqos)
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
        fqos->transport().user_transports.push_back(udp_transport);
    }
#ifndef __QNXNTO__
    auto shm_transport = std::make_shared<eprosima::fastdds::rtps::SharedMemTransportDescriptor>();
    fqos->transport().user_transports.push_back(shm_transport);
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

void QosConverter::LoadFlowControlProfilesFromPathToParticipantQos(DomainParticipantQos* fqos)
{
    auto flowcontrol_profiles_path =
        GetFlowControlProfilePathFromFastddsProfilePath(fastdds_profile_path);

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

    auto nameElem = root->FirstChildElement("name");
    if (nameElem) {
        flow_controller_name = std::string(nameElem->GetText());
        flow_control->name = flow_controller_name.c_str();
    }

    auto schedulerElem = root->FirstChildElement("scheduler");
    if (schedulerElem) {
        auto scheduler = std::string(schedulerElem->GetText());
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

    auto maxBytesElem = root->FirstChildElement("max_bytes_per_period");
    if (maxBytesElem) {
        flow_control->max_bytes_per_period = maxBytesElem->IntText();
    }

    auto periodElem = root->FirstChildElement("period_ms");
    if (periodElem) {
        flow_control->period_ms = periodElem->IntText();
    }

    fqos->flow_controllers().push_back(flow_control);
}

hmw_ret_t QosConverter::ConvertParticipantQosFromHmwToFastdds(hmw_domain_participant_qos_t* hqos,
                                                              DomainParticipantQos* fqos)
{
    if (hqos == HMW_PARTICIPANT_QOS_DEFAULT) {
        (*fqos) = PARTICIPANT_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &hqos->user_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->user_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->user_data().data_vec(vec);
    }

    fqos->entity_factory(hqos->entity_factory.autoenable_created_entities);

    if (hqos->participant_name) {
        fqos->name(std::string(hqos->participant_name));
    }

    fqos->transport().use_builtin_transports = false;

    if (HMW_RETCODE_OK !=
        SetMulticastLocatorsToFastddsParticipantQos(&hqos->multicast_locator_seq, fqos)) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    if (HMW_RETCODE_OK !=
        SetUnicastLocatorsToFastddsParticipantQos(&hqos->unicast_locator_seq, fqos)) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    AddUnicastLocatorsToWhiteList(&hqos->unicast_locator_seq, fqos);

    LoadFlowControlProfilesFromPathToParticipantQos(fqos);

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertPublisherQosFromHmwToFastdds(hmw_publisher_qos_t* hqos,
                                                            PublisherQos* fqos)
{
    if (hqos == HMW_PUBLISHER_QOS_DEFAULT) {
        (*fqos) = PUBLISHER_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    switch (hqos->presentation.access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            fqos->presentation().access_scope = INSTANCE_PRESENTATION_QOS;
            break;
        case HMW_TOPIC_PRESENTATION_QOS:
            fqos->presentation().access_scope = TOPIC_PRESENTATION_QOS;
            break;
        case HMW_GROUP_PRESENTATION_QOS:
            fqos->presentation().access_scope = GROUP_PRESENTATION_QOS;
            break;
    }
    fqos->presentation().coherent_access = hqos->presentation.coherent_access;
    fqos->presentation().ordered_access = hqos->presentation.ordered_access;

    // ! TODO: hmw_partition_qos_policy_t

    int seq_size = SIZE_SEQUENCE(octet, &hqos->group_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->group_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->group_data().data_vec(vec);
    }

    fqos->entity_factory().autoenable_created_entities =
        hqos->entity_factory.autoenable_created_entities;

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertSubscriberQosFromHmwToFastdds(hmw_subscriber_qos_t* hqos,
                                                             SubscriberQos* fqos)
{
    if (hqos == HMW_SUBSCRIBER_QOS_DEFAULT) {
        (*fqos) = SUBSCRIBER_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    switch (hqos->presentation.access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            fqos->presentation().access_scope = INSTANCE_PRESENTATION_QOS;
            break;
        case HMW_TOPIC_PRESENTATION_QOS:
            fqos->presentation().access_scope = TOPIC_PRESENTATION_QOS;
            break;
        case HMW_GROUP_PRESENTATION_QOS:
            fqos->presentation().access_scope = GROUP_PRESENTATION_QOS;
            break;
    }
    fqos->presentation().coherent_access = hqos->presentation.coherent_access;
    fqos->presentation().ordered_access = hqos->presentation.ordered_access;

    // ! TODO: hmw_partition_qos_policy_t

    int seq_size = SIZE_SEQUENCE(octet, &hqos->group_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->group_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->group_data().data_vec(vec);
    }

    fqos->entity_factory().autoenable_created_entities =
        hqos->entity_factory.autoenable_created_entities;

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertTopicQosFromHmwToFastdds(hmw_topic_qos_t* hqos, TopicQos* fqos)
{
    if (hqos == HMW_TOPIC_QOS_DEFAULT) {
        (*fqos) = TOPIC_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &hqos->topic_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->topic_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->topic_data().data_vec(vec);
    }

    switch (hqos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            fqos->durability().kind = VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            fqos->durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            fqos->durability().kind = TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            fqos->durability().kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    fqos->durability_service().service_cleanup_delay.seconds =
        hqos->durability_service.service_cleanup_delay.sec;
    fqos->durability_service().service_cleanup_delay.nanosec =
        hqos->durability_service.service_cleanup_delay.nanosec;
    switch (hqos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            fqos->durability_service().history_kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            fqos->durability_service().history_kind = KEEP_ALL_HISTORY_QOS;
            break;
    }
    fqos->durability_service().history_depth = hqos->durability_service.history_depth;
    fqos->durability_service().max_samples = hqos->durability_service.max_samples;
    fqos->durability_service().max_instances = hqos->durability_service.max_instances;
    fqos->durability_service().max_samples_per_instance =
        hqos->durability_service.max_samples_per_instance;

    fqos->deadline().period.seconds = hqos->deadline.period.sec;
    fqos->deadline().period.nanosec = hqos->deadline.period.nanosec;

    fqos->latency_budget().duration.seconds = hqos->latency_budget.duration.sec;
    fqos->latency_budget().duration.nanosec = hqos->latency_budget.duration.nanosec;

    switch (hqos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            fqos->liveliness().kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            fqos->liveliness().kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            fqos->liveliness().kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    fqos->liveliness().lease_duration.seconds = hqos->liveliness.lease_duration.sec;
    fqos->liveliness().lease_duration.nanosec = hqos->liveliness.lease_duration.nanosec;

    switch (hqos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            fqos->reliability().kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            fqos->reliability().kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    fqos->reliability().max_blocking_time.seconds = hqos->reliability.max_blocking_time.sec;
    fqos->reliability().max_blocking_time.nanosec = hqos->reliability.max_blocking_time.nanosec;

    switch (hqos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            fqos->destination_order().kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            fqos->destination_order().kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (hqos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            fqos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            fqos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    fqos->history().depth = hqos->history.depth;

    fqos->resource_limits().max_samples = hqos->resource_limits.max_samples;
    fqos->resource_limits().max_instances = hqos->resource_limits.max_instances;
    fqos->resource_limits().max_samples_per_instance =
        hqos->resource_limits.max_samples_per_instance;

    fqos->transport_priority().value = hqos->transport_priority.value;

    fqos->lifespan().duration.seconds = hqos->lifespan.duration.sec;
    fqos->lifespan().duration.nanosec = hqos->lifespan.duration.nanosec;

    switch (hqos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            fqos->ownership().kind = SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            fqos->ownership().kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataWriterQosFromHmwToFastdds(hmw_datawriter_qos_t* hqos,
                                                             DataWriterQos* fqos)
{
    if (hqos == HMW_DATAWRITER_QOS_DEFAULT) {
        (*fqos) = DATAWRITER_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    switch (hqos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            fqos->durability().kind = VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            fqos->durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            fqos->durability().kind = TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            fqos->durability().kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    fqos->durability_service().service_cleanup_delay.seconds =
        hqos->durability_service.service_cleanup_delay.sec;
    fqos->durability_service().service_cleanup_delay.nanosec =
        hqos->durability_service.service_cleanup_delay.nanosec;
    switch (hqos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            fqos->durability_service().history_kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            fqos->durability_service().history_kind = KEEP_ALL_HISTORY_QOS;
            break;
    }
    fqos->durability_service().history_depth = hqos->durability_service.history_depth;
    fqos->durability_service().max_samples = hqos->durability_service.max_samples;
    fqos->durability_service().max_instances = hqos->durability_service.max_instances;
    fqos->durability_service().max_samples_per_instance =
        hqos->durability_service.max_samples_per_instance;

    fqos->deadline().period.seconds = hqos->deadline.period.sec;
    fqos->deadline().period.nanosec = hqos->deadline.period.nanosec;

    fqos->latency_budget().duration.seconds = hqos->latency_budget.duration.sec;
    fqos->latency_budget().duration.nanosec = hqos->latency_budget.duration.nanosec;

    switch (hqos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            fqos->liveliness().kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            fqos->liveliness().kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            fqos->liveliness().kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    fqos->liveliness().lease_duration.seconds = hqos->liveliness.lease_duration.sec;
    fqos->liveliness().lease_duration.nanosec = hqos->liveliness.lease_duration.nanosec;

    switch (hqos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            fqos->reliability().kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            fqos->reliability().kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    fqos->reliability().max_blocking_time.seconds = hqos->reliability.max_blocking_time.sec;
    fqos->reliability().max_blocking_time.nanosec = hqos->reliability.max_blocking_time.nanosec;

    switch (hqos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            fqos->destination_order().kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            fqos->destination_order().kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (hqos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            fqos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            fqos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    fqos->history().depth = hqos->history.depth;

    fqos->resource_limits().max_samples = hqos->resource_limits.max_samples;
    fqos->resource_limits().max_instances = hqos->resource_limits.max_instances;
    fqos->resource_limits().max_samples_per_instance =
        hqos->resource_limits.max_samples_per_instance;

    fqos->transport_priority().value = hqos->transport_priority.value;

    fqos->lifespan().duration.seconds = hqos->lifespan.duration.sec;
    fqos->lifespan().duration.nanosec = hqos->lifespan.duration.nanosec;

    int seq_size = SIZE_SEQUENCE(octet, &hqos->user_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->user_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->user_data().data_vec(vec);
    }

    switch (hqos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            fqos->ownership().kind = SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            fqos->ownership().kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    fqos->ownership_strength().value = hqos->ownership_strength.value;

    fqos->writer_data_lifecycle().autodispose_unregistered_instances =
        hqos->writer_data_lifecycle.autodispose_unregistered_instances;

    // flow controller
    if (is_flow_controller_profiles_exist && !flow_controller_name.empty()) {
        fqos->publish_mode().flow_controller_name = flow_controller_name.c_str();
    }

    return HMW_RETCODE_OK;
}

hmw_ret_t QosConverter::ConvertDataReaderQosFromHmwToFastdds(hmw_datareader_qos_t* hqos,
                                                             DataReaderQos* fqos)
{
    if (hqos == HMW_DATAREADER_QOS_DEFAULT) {
        (*fqos) = DATAREADER_QOS_DEFAULT;
        return HMW_RETCODE_OK;
    }

    switch (hqos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            fqos->durability().kind = VOLATILE_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            fqos->durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
            break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            fqos->durability().kind = TRANSIENT_DURABILITY_QOS;
            break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            fqos->durability().kind = PERSISTENT_DURABILITY_QOS;
            break;
    }

    fqos->deadline().period.seconds = hqos->deadline.period.sec;
    fqos->deadline().period.nanosec = hqos->deadline.period.nanosec;

    fqos->latency_budget().duration.seconds = hqos->latency_budget.duration.sec;
    fqos->latency_budget().duration.nanosec = hqos->latency_budget.duration.nanosec;

    switch (hqos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            fqos->liveliness().kind = AUTOMATIC_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            fqos->liveliness().kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            fqos->liveliness().kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
            break;
    }
    fqos->liveliness().lease_duration.seconds = hqos->liveliness.lease_duration.sec;
    fqos->liveliness().lease_duration.nanosec = hqos->liveliness.lease_duration.nanosec;

    switch (hqos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            fqos->reliability().kind = BEST_EFFORT_RELIABILITY_QOS;
            break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            fqos->reliability().kind = RELIABLE_RELIABILITY_QOS;
            break;
    }
    fqos->reliability().max_blocking_time.seconds = hqos->reliability.max_blocking_time.sec;
    fqos->reliability().max_blocking_time.nanosec = hqos->reliability.max_blocking_time.nanosec;

    switch (hqos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            fqos->destination_order().kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            fqos->destination_order().kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
            break;
    }

    switch (hqos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            fqos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            fqos->history().kind = KEEP_LAST_HISTORY_QOS;
            break;
    }
    fqos->history().depth = hqos->history.depth;

    fqos->resource_limits().max_samples = hqos->resource_limits.max_samples;
    fqos->resource_limits().max_instances = hqos->resource_limits.max_instances;
    fqos->resource_limits().max_samples_per_instance =
        hqos->resource_limits.max_samples_per_instance;

    int seq_size = SIZE_SEQUENCE(octet, &hqos->user_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->user_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->user_data().data_vec(vec);
    }

    switch (hqos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS:
            fqos->ownership().kind = SHARED_OWNERSHIP_QOS;
            break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS:
            fqos->ownership().kind = EXCLUSIVE_OWNERSHIP_QOS;
            break;
    }

    fqos->time_based_filter().minimum_separation.seconds =
        hqos->time_based_filter.minimum_separation.sec;
    fqos->time_based_filter().minimum_separation.nanosec =
        hqos->time_based_filter.minimum_separation.nanosec;

    fqos->reader_data_lifecycle().autopurge_no_writer_samples_delay.seconds =
        hqos->reader_data_lifecycle.autopurge_nowriter_samples_delay.sec;
    fqos->reader_data_lifecycle().autopurge_no_writer_samples_delay.nanosec =
        hqos->reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec;
    fqos->reader_data_lifecycle().autopurge_disposed_samples_delay.seconds =
        hqos->reader_data_lifecycle.autopurge_disposed_samples_delay.sec;
    fqos->reader_data_lifecycle().autopurge_disposed_samples_delay.nanosec =
        hqos->reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec;

    return HMW_RETCODE_OK;
}