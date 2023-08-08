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

#include <gtest/gtest.h>
#include "dal_greenstonedds/utils/ConfigParse.h"
#include "dal_greenstonedds/converter/QosConverter.hpp"

inline uint32_t nansec2fraction(uint64_t nansec)
{
    return nansec * (1L << 32L) / 1000000000L;
}

inline uint64_t fraction2nansec(uint32_t fraction)
{
    return (UINT64_T(fraction) * 1000000000L + 999999999) / (UINT64_T(1L) << 32L);
}

TEST(participant_qos_convert_default, test_convert_qos)
{
    dal_ret_t ret;
    GsParticipantQosPtr g_qos = std::make_shared<dds::domain::DomainParticipantQos>();

    ret = QosConverter::GetInstance()->ConvertParticipantQosFromDalToGsdds(
        DAL_PARTICIPANT_QOS_DEFAULT, g_qos);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
}

TEST(publisher_qos_convert_default, test_convert_qos)
{
    dal_ret_t ret;
    GsPublisherQosPtr g_qos = std::make_shared<dds::pub::PublisherQos>();
    ret = QosConverter::GetInstance()->ConvertPublisherQosFromDalToGsdds(DAL_PUBLISHER_QOS_DEFAULT,
                                                                         g_qos);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
}

TEST(subscriber_qos_convert_default, test_convert_qos)
{
    dal_ret_t ret;
    GsSubscriberQosPtr g_qos = std::make_shared<dds::sub::SubscriberQos>();
    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromDalToGsdds(
        DAL_SUBSCRIBER_QOS_DEFAULT, g_qos);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
}

TEST(topic_qos_convert_default, test_convert_qos)
{
    dal_ret_t ret;
    GsTopicQosPtr g_qos = std::make_shared<dds::topic::TopicQos>();
    ret = QosConverter::GetInstance()->ConvertTopicQosFromDalToGsdds(DAL_TOPIC_QOS_DEFAULT, g_qos);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
}

TEST(datawriter_qos_convert_default, test_convert_qos)
{
    dal_ret_t ret;
    GsWriterQosPtr g_qos = std::make_shared<dds::pub::DataWriterQos>();
    ret = QosConverter::GetInstance()->ConvertDataWriterQosFromDalToGsdds(
        DAL_DATAWRITER_QOS_DEFAULT, g_qos);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
}

TEST(datareader_qos_convert_default, test_convert_qos)
{
    dal_ret_t ret;
    GsReaderQosPtr g_qos = std::make_shared<dds::sub::DataReaderQos>();
    ret = QosConverter::GetInstance()->ConvertDataReaderQosFromDalToGsdds(
        DAL_DATAREADER_QOS_DEFAULT, g_qos);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
}

TEST(participant_qos_convert, test_convert_qos)
{
    dal_ret_t ret;
    dal_domain_participant_qos_t h_qos;
    GsParticipantQosPtr g_qos = std::make_shared<dds::domain::DomainParticipantQos>();

    INIT_SEQUENCE(octet, &h_qos.user_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 22);
    h_qos.entity_factory.autoenable_created_entities = DAL_TRUE;

    dal_locator_t hLocator = {.kind = dal_locator_kind_t::DAL_LOCATOR_KIND_UDPv4, .port = 0};
    memset(hLocator.address, 0, DAL_LOCATOR_ADDR_LEN);
    std::string ipStr = "239.255.0.5";
    memcpy(hLocator.address, ipStr.c_str(), ipStr.length());
    INIT_SEQUENCE(dal_locator_t, &h_qos.multicast_locator_seq);
    PUSH_BACK_SEQUENCE(dal_locator_t, &h_qos.multicast_locator_seq, hLocator);
    memset(hLocator.address, 0, DAL_LOCATOR_ADDR_LEN);
    ipStr = "127.0.0.1";
    memcpy(hLocator.address, ipStr.c_str(), ipStr.length());
    INIT_SEQUENCE(dal_locator_t, &h_qos.unicast_locator_seq);
    PUSH_BACK_SEQUENCE(dal_locator_t, &h_qos.unicast_locator_seq, hLocator);

    ret = QosConverter::GetInstance()->ConvertParticipantQosFromDalToGsdds(&h_qos, g_qos);
    EXPECT_EQ(ret, DAL_RETCODE_OK);
    EXPECT_EQ(g_qos->user_data.value[0], 11);
    EXPECT_EQ(g_qos->user_data.value[1], 22);
    EXPECT_EQ(g_qos->entity_factory.autoenable_created_entities, true);
}

TEST(publisher_qos_convert, test_convert_qos)
{
    dal_ret_t ret;
    dal_publisher_qos_t h_qos;
    GsPublisherQosPtr g_qos = std::make_shared<dds::pub::PublisherQos>();

    h_qos.presentation.access_scope =
        dal_presentation_qos_policy_access_scope_kind_e::DAL_TOPIC_PRESENTATION_QOS;
    h_qos.presentation.coherent_access = DAL_TRUE;
    h_qos.presentation.ordered_access = DAL_TRUE;
    // TODO: dal_partition_qos_policy_t
    INIT_SEQUENCE(octet, &h_qos.group_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.group_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.group_data.value, 22);
    h_qos.entity_factory.autoenable_created_entities = DAL_TRUE;

    ret = QosConverter::GetInstance()->ConvertPublisherQosFromDalToGsdds(&h_qos, g_qos);

    EXPECT_EQ(ret, DAL_RETCODE_OK);
    EXPECT_EQ(g_qos->presentation.access_scope,
              PresentationQosPolicyAccessScopeKind::TOPIC_PRESENTATION_QOS);
    EXPECT_EQ(g_qos->presentation.coherent_access, true);
    EXPECT_EQ(g_qos->presentation.ordered_access, true);
    EXPECT_EQ(g_qos->group_data.value[0], 11);
    EXPECT_EQ(g_qos->group_data.value[1], 22);
    EXPECT_EQ(g_qos->entity_factory.autoenable_created_entities, true);
}

TEST(subscriber_qos_convert, test_convert_qos)
{
    dal_ret_t ret;
    dal_subscriber_qos_t h_qos;
    GsSubscriberQosPtr g_qos = std::make_shared<dds::sub::SubscriberQos>();

    h_qos.presentation.access_scope = DAL_GROUP_PRESENTATION_QOS;
    h_qos.presentation.coherent_access = DAL_TRUE;
    h_qos.presentation.ordered_access = DAL_TRUE;
    // TODO: dal_partition_qos_policy_t
    INIT_SEQUENCE(octet, &h_qos.group_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.group_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.group_data.value, 22);
    h_qos.entity_factory.autoenable_created_entities = DAL_TRUE;

    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromDalToGsdds(&h_qos, g_qos);

    EXPECT_EQ(ret, DAL_RETCODE_OK);
    EXPECT_EQ(g_qos->presentation.access_scope,
              PresentationQosPolicyAccessScopeKind::GROUP_PRESENTATION_QOS);
    EXPECT_EQ(g_qos->presentation.coherent_access, true);
    EXPECT_EQ(g_qos->presentation.ordered_access, true);
    EXPECT_EQ(g_qos->group_data.value[0], 11);
    EXPECT_EQ(g_qos->group_data.value[1], 22);
    EXPECT_EQ(g_qos->entity_factory.autoenable_created_entities, true);
}

TEST(topic_qos_convert, test_convert_qos)
{
    dal_ret_t ret;
    dal_topic_qos_t h_qos;
    GsTopicQosPtr g_qos = std::make_shared<dds::topic::TopicQos>();

    INIT_SEQUENCE(octet, &h_qos.topic_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.topic_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.topic_data.value, 22);
    h_qos.durability.kind = DAL_TRANSIENT_LOCAL_DURABILITY_QOS;
    h_qos.durability_service.service_cleanup_delay.sec = 111;
    h_qos.durability_service.service_cleanup_delay.nanosec = 222;
    h_qos.durability_service.history_kind = DAL_KEEP_ALL_HISTORY_QOS;
    h_qos.durability_service.history_depth = 111;
    h_qos.durability_service.max_samples = 222;
    h_qos.durability_service.max_instances = 333;
    h_qos.durability_service.max_samples_per_instance = 444;
    h_qos.deadline.period.sec = 555;
    h_qos.deadline.period.nanosec = 666;
    h_qos.latency_budget.duration.sec = 777;
    h_qos.latency_budget.duration.nanosec = 888;
    h_qos.liveliness.kind = DAL_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
    h_qos.liveliness.lease_duration.sec = 111;
    h_qos.liveliness.lease_duration.nanosec = 222;
    h_qos.reliability.kind = DAL_RELIABLE_RELIABILITY_QOS;
    h_qos.reliability.max_blocking_time.sec = 333;
    h_qos.reliability.max_blocking_time.nanosec = 444;
    h_qos.destination_order.kind = DAL_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
    h_qos.history.kind = DAL_KEEP_ALL_HISTORY_QOS;
    h_qos.history.depth = 555;
    h_qos.resource_limits.max_samples = 666;
    h_qos.resource_limits.max_instances = 777;
    h_qos.resource_limits.max_samples_per_instance = 888;
    h_qos.transport_priority.value = 3;
    h_qos.lifespan.duration.sec = 111;
    h_qos.lifespan.duration.nanosec = 222;
    h_qos.ownership.kind = DAL_EXCLUSIVE_OWNERSHIP_QOS;

    ret = QosConverter::GetInstance()->ConvertTopicQosFromDalToGsdds(&h_qos, g_qos);

    EXPECT_EQ(ret, DAL_RETCODE_OK);
    EXPECT_EQ(g_qos->topic_data.value.at(0), 11);
    EXPECT_EQ(g_qos->topic_data.value.at(1), 22);
    EXPECT_EQ(g_qos->durability.kind, DurabilityQosPolicyKind::TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(g_qos->durability_service.service_cleanup_delay.seconds, 111);
    EXPECT_EQ(fraction2nansec(g_qos->durability_service.service_cleanup_delay.fraction), 222);
    EXPECT_EQ(g_qos->durability_service.history_kind, KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(g_qos->durability_service.history_depth, 111);
    EXPECT_EQ(g_qos->durability_service.max_samples, 222);
    EXPECT_EQ(g_qos->durability_service.max_instances, 333);
    EXPECT_EQ(g_qos->durability_service.max_samples_per_instance, 444);
    EXPECT_EQ(g_qos->deadline.period.seconds, 555);
    EXPECT_EQ(fraction2nansec(g_qos->deadline.period.fraction), 666);
    EXPECT_EQ(g_qos->latency_budget.duration.seconds, 777);
    EXPECT_EQ(fraction2nansec(g_qos->latency_budget.duration.fraction), 888);
    EXPECT_EQ(g_qos->liveliness.kind,
              LivelinessQosPolicyKind::MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
    EXPECT_EQ(g_qos->liveliness.lease_duration.seconds, 111);
    EXPECT_EQ(fraction2nansec(g_qos->liveliness.lease_duration.fraction), 222);
    EXPECT_EQ(g_qos->reliability.kind, ReliabilityQosPolicyKind::RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(g_qos->reliability.max_blocking_time.seconds, 333);
    EXPECT_EQ(fraction2nansec(g_qos->reliability.max_blocking_time.fraction), 444);
    EXPECT_EQ(g_qos->destination_order.kind,
              DestinationOrderQosPolicyKind::BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS);
    EXPECT_EQ(g_qos->history.kind, HistoryQosPolicyKind::KEEP_LAST_HISTORY_QOS);
    EXPECT_EQ(g_qos->history.depth, 555);
    EXPECT_EQ(g_qos->resource_limits.max_samples, 666);
    EXPECT_EQ(g_qos->resource_limits.max_instances, 777);
    EXPECT_EQ(g_qos->resource_limits.max_samples_per_instance, 888);
    EXPECT_EQ(g_qos->transport_priority.value, 3);
    EXPECT_EQ(g_qos->lifespan.duration.seconds, 111);
    EXPECT_EQ(fraction2nansec(g_qos->lifespan.duration.fraction), 222);
    EXPECT_EQ(g_qos->ownership.kind, OwnershipQosPolicyKind::EXCLUSIVE_OWNERSHIP_QOS);
}

TEST(datawriter_qos_convert, test_convert_qos)
{
    dal_ret_t ret;
    dal_datawriter_qos_t h_qos;
    GsWriterQosPtr g_qos = std::make_shared<dds::pub::DataWriterQos>();

    h_qos.durability.kind = DAL_TRANSIENT_LOCAL_DURABILITY_QOS;
    h_qos.durability_service.service_cleanup_delay.sec = 111;
    h_qos.durability_service.service_cleanup_delay.nanosec = 222;
    h_qos.durability_service.history_kind = DAL_KEEP_ALL_HISTORY_QOS;
    h_qos.durability_service.history_depth = 111;
    h_qos.durability_service.max_samples = 222;
    h_qos.durability_service.max_instances = 333;
    h_qos.durability_service.max_samples_per_instance = 444;
    h_qos.deadline.period.sec = 555;
    h_qos.deadline.period.nanosec = 666;
    h_qos.latency_budget.duration.sec = 777;
    h_qos.latency_budget.duration.nanosec = 888;
    h_qos.liveliness.kind = DAL_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
    h_qos.liveliness.lease_duration.sec = 111;
    h_qos.liveliness.lease_duration.nanosec = 222;
    h_qos.reliability.kind = DAL_RELIABLE_RELIABILITY_QOS;
    h_qos.reliability.max_blocking_time.sec = 333;
    h_qos.reliability.max_blocking_time.nanosec = 444;
    h_qos.destination_order.kind = DAL_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
    h_qos.history.kind = DAL_KEEP_ALL_HISTORY_QOS;
    h_qos.history.depth = 555;
    h_qos.resource_limits.max_samples = 666;
    h_qos.resource_limits.max_instances = 777;
    h_qos.resource_limits.max_samples_per_instance = 888;
    h_qos.transport_priority.value = 3;
    h_qos.lifespan.duration.sec = 111;
    h_qos.lifespan.duration.nanosec = 222;
    INIT_SEQUENCE(octet, &h_qos.user_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 22);
    h_qos.ownership.kind = DAL_EXCLUSIVE_OWNERSHIP_QOS;
    h_qos.ownership_strength.value = 4;
    h_qos.writer_data_lifecycle.autodispose_unregistered_instances = 5;

    ret = QosConverter::GetInstance()->ConvertDataWriterQosFromDalToGsdds(&h_qos, g_qos);

    EXPECT_EQ(ret, DAL_RETCODE_OK);
    EXPECT_EQ(g_qos->durability.kind, TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(g_qos->durability_service.service_cleanup_delay.seconds, 111);
    EXPECT_EQ(fraction2nansec(g_qos->durability_service.service_cleanup_delay.fraction), 222);
    EXPECT_EQ(g_qos->durability_service.history_kind, KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(g_qos->durability_service.history_depth, 111);
    EXPECT_EQ(g_qos->durability_service.max_samples, 222);
    EXPECT_EQ(g_qos->durability_service.max_instances, 333);
    EXPECT_EQ(g_qos->durability_service.max_samples_per_instance, 444);
    EXPECT_EQ(g_qos->deadline.period.seconds, 555);
    EXPECT_EQ(fraction2nansec(g_qos->deadline.period.fraction), 666);
    EXPECT_EQ(g_qos->latency_budget.duration.seconds, 777);
    EXPECT_EQ(fraction2nansec(g_qos->latency_budget.duration.fraction), 888);
    EXPECT_EQ(g_qos->liveliness.kind, MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
    EXPECT_EQ(g_qos->liveliness.lease_duration.seconds, 111);
    EXPECT_EQ(fraction2nansec(g_qos->liveliness.lease_duration.fraction), 222);
    EXPECT_EQ(g_qos->reliability.kind, RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(g_qos->reliability.max_blocking_time.seconds, 333);
    EXPECT_EQ(fraction2nansec(g_qos->reliability.max_blocking_time.fraction), 444);
    EXPECT_EQ(g_qos->destination_order.kind, BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS);
    EXPECT_EQ(g_qos->history.kind, KEEP_LAST_HISTORY_QOS);
    EXPECT_EQ(g_qos->history.depth, 555);
    EXPECT_EQ(g_qos->resource_limits.max_samples, 666);
    EXPECT_EQ(g_qos->resource_limits.max_instances, 777);
    EXPECT_EQ(g_qos->resource_limits.max_samples_per_instance, 888);
    EXPECT_EQ(g_qos->transport_priority.value, 3);
    EXPECT_EQ(g_qos->life_span.duration.seconds, 111);
    EXPECT_EQ(fraction2nansec(g_qos->life_span.duration.fraction), 222);
    EXPECT_EQ(g_qos->user_data.value.at(0), 11);
    EXPECT_EQ(g_qos->user_data.value.at(1), 22);
    EXPECT_EQ(g_qos->ownership.kind, EXCLUSIVE_OWNERSHIP_QOS);
    EXPECT_EQ(g_qos->ownership_strength.value, 4);
    EXPECT_EQ(g_qos->writer_data_lifecycle.autodispose_unregistered_instances, true);
}

TEST(datareader_qos_convert, test_convert_qos)
{
    dal_ret_t ret;
    dal_datareader_qos_t h_qos;
    GsReaderQosPtr g_qos = std::make_shared<dds::sub::DataReaderQos>();

    h_qos.durability.kind = DAL_TRANSIENT_LOCAL_DURABILITY_QOS;
    h_qos.deadline.period.sec = 555;
    h_qos.deadline.period.nanosec = 666;
    h_qos.latency_budget.duration.sec = 777;
    h_qos.latency_budget.duration.nanosec = 888;
    h_qos.liveliness.kind = DAL_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
    h_qos.liveliness.lease_duration.sec = 111;
    h_qos.liveliness.lease_duration.nanosec = 222;
    h_qos.reliability.kind = DAL_RELIABLE_RELIABILITY_QOS;
    h_qos.reliability.max_blocking_time.sec = 333;
    h_qos.reliability.max_blocking_time.nanosec = 444;
    h_qos.destination_order.kind = DAL_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
    h_qos.history.kind = DAL_KEEP_ALL_HISTORY_QOS;
    h_qos.history.depth = 555;
    h_qos.resource_limits.max_samples = 666;
    h_qos.resource_limits.max_instances = 777;
    h_qos.resource_limits.max_samples_per_instance = 888;
    INIT_SEQUENCE(octet, &h_qos.user_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 22);
    h_qos.ownership.kind = DAL_EXCLUSIVE_OWNERSHIP_QOS;
    h_qos.time_based_filter.minimum_separation.sec = 11;
    h_qos.time_based_filter.minimum_separation.nanosec = 22;
    h_qos.reader_data_lifecycle.autopurge_nowriter_samples_delay.sec = 33;
    h_qos.reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec = 44;
    h_qos.reader_data_lifecycle.autopurge_disposed_samples_delay.sec = 55;
    h_qos.reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec = 66;

    ret = QosConverter::GetInstance()->ConvertDataReaderQosFromDalToGsdds(&h_qos, g_qos);

    EXPECT_EQ(ret, DAL_RETCODE_OK);
    EXPECT_EQ(g_qos->durability.kind, DurabilityQosPolicyKind::TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(g_qos->deadline.period.seconds, 555);
    EXPECT_EQ(fraction2nansec(g_qos->deadline.period.fraction), 666);
    EXPECT_EQ(g_qos->latency_budget.duration.seconds, 777);
    EXPECT_EQ(fraction2nansec(g_qos->latency_budget.duration.fraction), 888);
    EXPECT_EQ(g_qos->liveliness.kind,
              LivelinessQosPolicyKind::MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
    EXPECT_EQ(g_qos->liveliness.lease_duration.seconds, 111);
    EXPECT_EQ(fraction2nansec(g_qos->liveliness.lease_duration.fraction), 222);
    EXPECT_EQ(g_qos->reliability.kind, ReliabilityQosPolicyKind::RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(g_qos->reliability.max_blocking_time.seconds, 333);
    EXPECT_EQ(fraction2nansec(g_qos->reliability.max_blocking_time.fraction), 444);
    EXPECT_EQ(g_qos->destination_order.kind,
              DestinationOrderQosPolicyKind::BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS);
    EXPECT_EQ(g_qos->history.kind, HistoryQosPolicyKind::KEEP_LAST_HISTORY_QOS);
    EXPECT_EQ(g_qos->history.depth, 555);
    EXPECT_EQ(g_qos->resource_limits.max_samples, 666);
    EXPECT_EQ(g_qos->resource_limits.max_instances, 777);
    EXPECT_EQ(g_qos->resource_limits.max_samples_per_instance, 888);
    EXPECT_EQ(g_qos->user_data.value.at(0), 11);
    EXPECT_EQ(g_qos->user_data.value.at(1), 22);
    EXPECT_EQ(g_qos->ownership.kind, OwnershipQosPolicyKind::EXCLUSIVE_OWNERSHIP_QOS);
    EXPECT_EQ(g_qos->time_based_filter.minimum_separation.seconds, 11);
    EXPECT_EQ(fraction2nansec(g_qos->time_based_filter.minimum_separation.fraction), 22);
    EXPECT_EQ(g_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.seconds, 33);
    EXPECT_EQ(
        fraction2nansec(g_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay.fraction),
        44);
    EXPECT_EQ(g_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.seconds, 55);
    EXPECT_EQ(
        fraction2nansec(g_qos->reader_data_lifecycle.autopurge_disposed_samples_delay.fraction),
        66);
}
