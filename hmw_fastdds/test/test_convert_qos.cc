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

#include <gtest/gtest.h>

#include "hmw_fastdds/converter/QosConverter.hpp"

TEST(participant_qos_convert_default, test_convert_qos)
{
    hmw_ret_t ret;
    DomainParticipantQos fqos;
    ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToFastdds(
        HMW_PARTICIPANT_QOS_DEFAULT, &fqos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos, PARTICIPANT_QOS_DEFAULT);
}

TEST(publisher_qos_convert_default, test_convert_qos)
{
    hmw_ret_t ret;
    PublisherQos fqos;

    ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToFastdds(
        HMW_PUBLISHER_QOS_DEFAULT, &fqos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos, PUBLISHER_QOS_DEFAULT);
}

TEST(subscriber_qos_convert_default, test_convert_qos)
{
    hmw_ret_t ret;
    SubscriberQos fqos;

    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToFastdds(
        HMW_SUBSCRIBER_QOS_DEFAULT, &fqos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos, SUBSCRIBER_QOS_DEFAULT);
}

TEST(topic_qos_convert_default, test_convert_qos)
{
    hmw_ret_t ret;
    TopicQos fqos;

    ret = QosConverter::GetInstance()->ConvertTopicQosFromHmwToFastdds(
        HMW_TOPIC_QOS_DEFAULT, &fqos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos, TOPIC_QOS_DEFAULT);
}

TEST(datawriter_qos_convert_default, test_convert_qos)
{
    hmw_ret_t ret;
    DataWriterQos fqos;

    ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToFastdds(
        HMW_DATAWRITER_QOS_DEFAULT, &fqos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos, DATAWRITER_QOS_DEFAULT);
}

TEST(datareader_qos_convert_default, test_convert_qos)
{
    hmw_ret_t ret;
    DataReaderQos fqos;

    ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToFastdds(
        HMW_DATAREADER_QOS_DEFAULT, &fqos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos, DATAREADER_QOS_DEFAULT);
}

TEST(participant_qos_convert_with_locator, test_convert_qos)
{
    hmw_ret_t ret;
    hmw_domain_participant_qos_t hqos = {0};
    DomainParticipantQos fqos;
    const char* multicast_ip_1 = "239.123.121.1";
    const char* multicast_ip_2 = "239.111.222.2";
    const char* unicast_ip_1 = "192.168.131.132";
    const char* unicast_ip_2 = "192.168.131.145";
    hmw_locator_t m_locator_1;
    hmw_locator_t m_locator_2;
    hmw_locator_t u_locator_1;
    hmw_locator_t u_locator_2;
    m_locator_1.kind = HMW_LOCATOR_KIND_UDPv4;
    m_locator_2.kind = HMW_LOCATOR_KIND_UDPv4;
    u_locator_1.kind = HMW_LOCATOR_KIND_UDPv4;
    u_locator_2.kind = HMW_LOCATOR_KIND_UDPv4;
    memcpy(&m_locator_1.address, multicast_ip_1, strlen(multicast_ip_1));
    memcpy(&m_locator_2.address, multicast_ip_2, strlen(multicast_ip_2));
    memcpy(&u_locator_1.address, unicast_ip_1, strlen(unicast_ip_1));
    memcpy(&u_locator_2.address, unicast_ip_2, strlen(unicast_ip_2));

    INIT_SEQUENCE(octet, &hqos.user_data.value);
    PUSH_BACK_SEQUENCE(octet, &hqos.user_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &hqos.user_data.value, 22);

    hqos.entity_factory.autoenable_created_entities = TRUE;
    hqos.participant_name = "DefinedParticipant";
    hqos.localhost_only = TRUE;

    INIT_SEQUENCE_WITH_CAPACITY(hmw_locator_t, &hqos.multicast_locator_seq, 5);
    INIT_SEQUENCE_WITH_CAPACITY(hmw_locator_t, &hqos.unicast_locator_seq, 5);

    PUSH_BACK_SEQUENCE(hmw_locator_t, &hqos.multicast_locator_seq, m_locator_1);
    PUSH_BACK_SEQUENCE(hmw_locator_t, &hqos.multicast_locator_seq, m_locator_2);
    PUSH_BACK_SEQUENCE(hmw_locator_t, &hqos.unicast_locator_seq, u_locator_1);
    PUSH_BACK_SEQUENCE(hmw_locator_t, &hqos.unicast_locator_seq, u_locator_2);

    ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToFastdds(
        &hqos, &fqos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos.user_data().data_vec().at(0), 11);
    EXPECT_EQ(fqos.user_data().data_vec().at(1), 22);
    EXPECT_EQ(fqos.entity_factory().autoenable_created_entities, true);

    EXPECT_EQ(fqos.name(), "DefinedParticipant");

    EXPECT_EQ(fqos.transport().use_builtin_transports, false);
    EXPECT_EQ(fqos.transport().user_transports.size(), 2);

    EXPECT_EQ(fqos.wire_protocol().builtin.metatrafficMulticastLocatorList.size(), 2);
    EXPECT_EQ(fqos.wire_protocol().default_unicast_locator_list.size(), 2);
    EXPECT_EQ(fqos.wire_protocol().builtin.metatrafficUnicastLocatorList.size(), 2);
}

TEST(participant_qos_convert_no_locator, test_convert_qos)
{
    hmw_ret_t ret;
    hmw_domain_participant_qos_t hqos = {0};
    DomainParticipantQos fqos;

    INIT_SEQUENCE(octet, &hqos.user_data.value);
    PUSH_BACK_SEQUENCE(octet, &hqos.user_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &hqos.user_data.value, 22);

    hqos.localhost_only = FALSE;
    INIT_SEQUENCE_WITH_CAPACITY(hmw_locator_t, &hqos.multicast_locator_seq, 5);
    INIT_SEQUENCE_WITH_CAPACITY(hmw_locator_t, &hqos.unicast_locator_seq, 5);
    CLEAR_SEQUENCE(hmw_locator_t, &hqos.multicast_locator_seq);
    CLEAR_SEQUENCE(hmw_locator_t, &hqos.unicast_locator_seq);


    ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToFastdds(
        &hqos, &fqos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos.user_data().data_vec().at(0), 11);
    EXPECT_EQ(fqos.user_data().data_vec().at(1), 22);

    EXPECT_EQ(fqos.transport().user_transports.size(), 0);
    EXPECT_EQ(fqos.wire_protocol().builtin.metatrafficMulticastLocatorList.size(), 1);
    EXPECT_EQ(fqos.wire_protocol().default_unicast_locator_list.size(), 0);
    EXPECT_EQ(fqos.wire_protocol().builtin.metatrafficUnicastLocatorList.size(), 0);
}

TEST(publisher_qos_convert, test_convert_qos)
{
    hmw_ret_t ret;
    hmw_publisher_qos_t hqos;
    PublisherQos fqos;

    hqos.presentation.access_scope = HMW_TOPIC_PRESENTATION_QOS;
    hqos.presentation.coherent_access = TRUE;
    hqos.presentation.ordered_access = TRUE;
    // TODO: hmw_partition_qos_policy_t
    INIT_SEQUENCE(octet, &hqos.group_data.value);
    PUSH_BACK_SEQUENCE(octet, &hqos.group_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &hqos.group_data.value, 22);
    hqos.entity_factory.autoenable_created_entities = TRUE;

    ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToFastdds(
        &hqos, &fqos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos.presentation().access_scope, TOPIC_PRESENTATION_QOS);
    EXPECT_EQ(fqos.presentation().coherent_access, true);
    EXPECT_EQ(fqos.presentation().ordered_access, true);
    EXPECT_EQ(fqos.group_data().data_vec().at(0), 11);
    EXPECT_EQ(fqos.group_data().data_vec().at(1), 22);
    EXPECT_EQ(fqos.entity_factory().autoenable_created_entities, true);
}

TEST(subscriber_qos_convert, test_convert_qos)
{
    hmw_ret_t ret;
    hmw_subscriber_qos_t hqos;
    SubscriberQos fqos;

    hqos.presentation.access_scope = HMW_GROUP_PRESENTATION_QOS;
    hqos.presentation.coherent_access = TRUE;
    hqos.presentation.ordered_access = TRUE;
    // TODO: hmw_partition_qos_policy_t
    INIT_SEQUENCE(octet, &hqos.group_data.value);
    PUSH_BACK_SEQUENCE(octet, &hqos.group_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &hqos.group_data.value, 22);
    hqos.entity_factory.autoenable_created_entities = TRUE;

    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToFastdds(
        &hqos, &fqos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos.presentation().access_scope, GROUP_PRESENTATION_QOS);
    EXPECT_EQ(fqos.presentation().coherent_access, true);
    EXPECT_EQ(fqos.presentation().ordered_access, true);
    EXPECT_EQ(fqos.group_data().data_vec().at(0), 11);
    EXPECT_EQ(fqos.group_data().data_vec().at(1), 22);
    EXPECT_EQ(fqos.entity_factory().autoenable_created_entities, true);
}

TEST(topic_qos_convert, test_convert_qos)
{
    hmw_ret_t ret;
    hmw_topic_qos_t hqos;
    TopicQos fqos;

    INIT_SEQUENCE(octet, &hqos.topic_data.value);
    PUSH_BACK_SEQUENCE(octet, &hqos.topic_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &hqos.topic_data.value, 22);
    hqos.durability.kind = HMW_TRANSIENT_LOCAL_DURABILITY_QOS;
    hqos.durability_service.service_cleanup_delay.sec = 111;
    hqos.durability_service.service_cleanup_delay.nanosec = 222;
    hqos.durability_service.history_kind = HMW_KEEP_ALL_HISTORY_QOS;
    hqos.durability_service.history_depth = 111;
    hqos.durability_service.max_samples = 222;
    hqos.durability_service.max_instances = 333;
    hqos.durability_service.max_samples_per_instance = 444;
    hqos.deadline.period.sec = 555;
    hqos.deadline.period.nanosec = 666;
    hqos.latency_budget.duration.sec = 777;
    hqos.latency_budget.duration.nanosec = 888;
    hqos.liveliness.kind = HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
    hqos.liveliness.lease_duration.sec = 111;
    hqos.liveliness.lease_duration.nanosec = 222;
    hqos.reliability.kind = HMW_RELIABLE_RELIABILITY_QOS;
    hqos.reliability.max_blocking_time.sec = 333;
    hqos.reliability.max_blocking_time.nanosec = 444;
    hqos.destination_order.kind = HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
    hqos.history.kind = HMW_KEEP_ALL_HISTORY_QOS;
    hqos.history.depth = 555;
    hqos.resource_limits.max_samples = 666;
    hqos.resource_limits.max_instances = 777;
    hqos.resource_limits.max_samples_per_instance = 888;
    hqos.transport_priority.value = 3;
    hqos.lifespan.duration.sec = 111;
    hqos.lifespan.duration.nanosec = 222;
    hqos.ownership.kind = HMW_EXCLUSIVE_OWNERSHIP_QOS;

    ret = QosConverter::GetInstance()->ConvertTopicQosFromHmwToFastdds(&hqos,
                                                                       &fqos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos.topic_data().data_vec().at(0), 11);
    EXPECT_EQ(fqos.topic_data().data_vec().at(1), 22);
    EXPECT_EQ(fqos.durability().kind, TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(fqos.durability_service().service_cleanup_delay.seconds, 111);
    EXPECT_EQ(fqos.durability_service().service_cleanup_delay.nanosec, 222);
    EXPECT_EQ(fqos.durability_service().history_kind, KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(fqos.durability_service().history_depth, 111);
    EXPECT_EQ(fqos.durability_service().max_samples, 222);
    EXPECT_EQ(fqos.durability_service().max_instances, 333);
    EXPECT_EQ(fqos.durability_service().max_samples_per_instance, 444);
    EXPECT_EQ(fqos.deadline().period.seconds, 555);
    EXPECT_EQ(fqos.deadline().period.nanosec, 666);
    EXPECT_EQ(fqos.latency_budget().duration.seconds, 777);
    EXPECT_EQ(fqos.latency_budget().duration.nanosec, 888);
    EXPECT_EQ(fqos.liveliness().kind, MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
    EXPECT_EQ(fqos.liveliness().lease_duration.seconds, 111);
    EXPECT_EQ(fqos.liveliness().lease_duration.nanosec, 222);
    EXPECT_EQ(fqos.reliability().kind, RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(fqos.reliability().max_blocking_time.seconds, 333);
    EXPECT_EQ(fqos.reliability().max_blocking_time.nanosec, 444);
    EXPECT_EQ(fqos.destination_order().kind,
              BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS);
    EXPECT_EQ(fqos.history().kind, KEEP_LAST_HISTORY_QOS);
    EXPECT_EQ(fqos.history().depth, 555);
    EXPECT_EQ(fqos.resource_limits().max_samples, 666);
    EXPECT_EQ(fqos.resource_limits().max_instances, 777);
    EXPECT_EQ(fqos.resource_limits().max_samples_per_instance, 888);
    EXPECT_EQ(fqos.transport_priority().value, 3);
    EXPECT_EQ(fqos.lifespan().duration.seconds, 111);
    EXPECT_EQ(fqos.lifespan().duration.nanosec, 222);
    EXPECT_EQ(fqos.ownership().kind, EXCLUSIVE_OWNERSHIP_QOS);
}

TEST(datawriter_qos_convert, test_convert_qos)
{
    hmw_ret_t ret;
    hmw_datawriter_qos_t hqos;
    DataWriterQos fqos;

    hqos.durability.kind = HMW_TRANSIENT_LOCAL_DURABILITY_QOS;
    hqos.durability_service.service_cleanup_delay.sec = 111;
    hqos.durability_service.service_cleanup_delay.nanosec = 222;
    hqos.durability_service.history_kind = HMW_KEEP_ALL_HISTORY_QOS;
    hqos.durability_service.history_depth = 111;
    hqos.durability_service.max_samples = 222;
    hqos.durability_service.max_instances = 333;
    hqos.durability_service.max_samples_per_instance = 444;
    hqos.deadline.period.sec = 555;
    hqos.deadline.period.nanosec = 666;
    hqos.latency_budget.duration.sec = 777;
    hqos.latency_budget.duration.nanosec = 888;
    hqos.liveliness.kind = HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
    hqos.liveliness.lease_duration.sec = 111;
    hqos.liveliness.lease_duration.nanosec = 222;
    hqos.reliability.kind = HMW_RELIABLE_RELIABILITY_QOS;
    hqos.reliability.max_blocking_time.sec = 333;
    hqos.reliability.max_blocking_time.nanosec = 444;
    hqos.destination_order.kind = HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
    hqos.history.kind = HMW_KEEP_ALL_HISTORY_QOS;
    hqos.history.depth = 555;
    hqos.resource_limits.max_samples = 666;
    hqos.resource_limits.max_instances = 777;
    hqos.resource_limits.max_samples_per_instance = 888;
    hqos.transport_priority.value = 3;
    hqos.lifespan.duration.sec = 111;
    hqos.lifespan.duration.nanosec = 222;
    INIT_SEQUENCE(octet, &hqos.user_data.value);
    PUSH_BACK_SEQUENCE(octet, &hqos.user_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &hqos.user_data.value, 22);
    hqos.ownership.kind = HMW_EXCLUSIVE_OWNERSHIP_QOS;
    hqos.ownership_strength.value = 4;
    hqos.writer_data_lifecycle.autodispose_unregistered_instances = 5;

    ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToFastdds(
        &hqos, &fqos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos.durability().kind, TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(fqos.durability_service().service_cleanup_delay.seconds, 111);
    EXPECT_EQ(fqos.durability_service().service_cleanup_delay.nanosec, 222);
    EXPECT_EQ(fqos.durability_service().history_kind, KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(fqos.durability_service().history_depth, 111);
    EXPECT_EQ(fqos.durability_service().max_samples, 222);
    EXPECT_EQ(fqos.durability_service().max_instances, 333);
    EXPECT_EQ(fqos.durability_service().max_samples_per_instance, 444);
    EXPECT_EQ(fqos.deadline().period.seconds, 555);
    EXPECT_EQ(fqos.deadline().period.nanosec, 666);
    EXPECT_EQ(fqos.latency_budget().duration.seconds, 777);
    EXPECT_EQ(fqos.latency_budget().duration.nanosec, 888);
    EXPECT_EQ(fqos.liveliness().kind, MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
    EXPECT_EQ(fqos.liveliness().lease_duration.seconds, 111);
    EXPECT_EQ(fqos.liveliness().lease_duration.nanosec, 222);
    EXPECT_EQ(fqos.reliability().kind, RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(fqos.reliability().max_blocking_time.seconds, 333);
    EXPECT_EQ(fqos.reliability().max_blocking_time.nanosec, 444);
    EXPECT_EQ(fqos.destination_order().kind,
              BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS);
    EXPECT_EQ(fqos.history().kind, KEEP_LAST_HISTORY_QOS);
    EXPECT_EQ(fqos.history().depth, 555);
    EXPECT_EQ(fqos.resource_limits().max_samples, 666);
    EXPECT_EQ(fqos.resource_limits().max_instances, 777);
    EXPECT_EQ(fqos.resource_limits().max_samples_per_instance, 888);
    EXPECT_EQ(fqos.transport_priority().value, 3);
    EXPECT_EQ(fqos.lifespan().duration.seconds, 111);
    EXPECT_EQ(fqos.lifespan().duration.nanosec, 222);
    EXPECT_EQ(fqos.user_data().data_vec().at(0), 11);
    EXPECT_EQ(fqos.user_data().data_vec().at(1), 22);
    EXPECT_EQ(fqos.ownership().kind, EXCLUSIVE_OWNERSHIP_QOS);
    EXPECT_EQ(fqos.ownership_strength().value, 4);
    EXPECT_EQ(fqos.writer_data_lifecycle().autodispose_unregistered_instances,
              true);
}

TEST(datareader_qos_convert, test_convert_qos)
{
    hmw_ret_t ret;
    hmw_datareader_qos_t hqos;
    DataReaderQos fqos;

    hqos.durability.kind = HMW_TRANSIENT_LOCAL_DURABILITY_QOS;
    hqos.deadline.period.sec = 555;
    hqos.deadline.period.nanosec = 666;
    hqos.latency_budget.duration.sec = 777;
    hqos.latency_budget.duration.nanosec = 888;
    hqos.liveliness.kind = HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
    hqos.liveliness.lease_duration.sec = 111;
    hqos.liveliness.lease_duration.nanosec = 222;
    hqos.reliability.kind = HMW_RELIABLE_RELIABILITY_QOS;
    hqos.reliability.max_blocking_time.sec = 333;
    hqos.reliability.max_blocking_time.nanosec = 444;
    hqos.destination_order.kind = HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
    hqos.history.kind = HMW_KEEP_ALL_HISTORY_QOS;
    hqos.history.depth = 555;
    hqos.resource_limits.max_samples = 666;
    hqos.resource_limits.max_instances = 777;
    hqos.resource_limits.max_samples_per_instance = 888;
    INIT_SEQUENCE(octet, &hqos.user_data.value);
    PUSH_BACK_SEQUENCE(octet, &hqos.user_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &hqos.user_data.value, 22);
    hqos.ownership.kind = HMW_EXCLUSIVE_OWNERSHIP_QOS;
    hqos.time_based_filter.minimum_separation.sec = 11;
    hqos.time_based_filter.minimum_separation.nanosec = 22;
    hqos.reader_data_lifecycle.autopurge_nowriter_samples_delay.sec = 33;
    hqos.reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec = 44;
    hqos.reader_data_lifecycle.autopurge_disposed_samples_delay.sec = 55;
    hqos.reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec = 66;

    ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToFastdds(
        &hqos, &fqos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(fqos.durability().kind, TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(fqos.deadline().period.seconds, 555);
    EXPECT_EQ(fqos.deadline().period.nanosec, 666);
    EXPECT_EQ(fqos.latency_budget().duration.seconds, 777);
    EXPECT_EQ(fqos.latency_budget().duration.nanosec, 888);
    EXPECT_EQ(fqos.liveliness().kind, MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
    EXPECT_EQ(fqos.liveliness().lease_duration.seconds, 111);
    EXPECT_EQ(fqos.liveliness().lease_duration.nanosec, 222);
    EXPECT_EQ(fqos.reliability().kind, RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(fqos.reliability().max_blocking_time.seconds, 333);
    EXPECT_EQ(fqos.reliability().max_blocking_time.nanosec, 444);
    EXPECT_EQ(fqos.destination_order().kind,
              BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS);
    EXPECT_EQ(fqos.history().kind, KEEP_LAST_HISTORY_QOS);
    EXPECT_EQ(fqos.history().depth, 555);
    EXPECT_EQ(fqos.resource_limits().max_samples, 666);
    EXPECT_EQ(fqos.resource_limits().max_instances, 777);
    EXPECT_EQ(fqos.resource_limits().max_samples_per_instance, 888);
    EXPECT_EQ(fqos.user_data().data_vec().at(0), 11);
    EXPECT_EQ(fqos.user_data().data_vec().at(1), 22);
    EXPECT_EQ(fqos.ownership().kind, EXCLUSIVE_OWNERSHIP_QOS);
    EXPECT_EQ(fqos.time_based_filter().minimum_separation.seconds, 11);
    EXPECT_EQ(fqos.time_based_filter().minimum_separation.nanosec, 22);
    EXPECT_EQ(
        fqos.reader_data_lifecycle().autopurge_no_writer_samples_delay.seconds,
        33);
    EXPECT_EQ(
        fqos.reader_data_lifecycle().autopurge_no_writer_samples_delay.nanosec,
        44);
    EXPECT_EQ(
        fqos.reader_data_lifecycle().autopurge_disposed_samples_delay.seconds,
        55);
    EXPECT_EQ(
        fqos.reader_data_lifecycle().autopurge_disposed_samples_delay.nanosec,
        66);
}
