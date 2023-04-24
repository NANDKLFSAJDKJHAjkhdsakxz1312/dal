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
#include "hmw_cyclonedds/converter/QosConverter.hpp"

TEST(QosConverter, ConvertParticipantQosFromHmwToCyclonedds_default)
{
    hmw_ret_t ret;
    dds_qos_t *c_qos = dds_create_qos();
    ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToCyclonedds(
        HMW_PARTICIPANT_QOS_DEFAULT, c_qos);
    dds_delete_qos(c_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    
    dds_qos_t *default_qos = dds_create_qos();
    int result = memcmp(c_qos, default_qos, sizeof(dds_qos_t));
    EXPECT_EQ(result, 0);
    dds_delete_qos(default_qos);
}

TEST(QosConverter, ConvertPublisherQosFromHmwToCyclonedds_default)
{
    hmw_ret_t ret;
    dds_qos_t *c_qos = dds_create_qos();

    ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToCyclonedds(
        HMW_PUBLISHER_QOS_DEFAULT, c_qos);
    dds_delete_qos(c_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    int result = memcmp(c_qos, &ddsi_default_qos_publisher_subscriber, sizeof(dds_qos_t));
    EXPECT_EQ(result, 0);
}

TEST(QosConverter, ConvertSubscriberQosFromHmwToCyclonedds_default)
{
    hmw_ret_t ret;
    dds_qos_t *c_qos = dds_create_qos();

    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToCyclonedds(
        HMW_SUBSCRIBER_QOS_DEFAULT, c_qos);
    dds_delete_qos(c_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    int result = memcmp(c_qos, &ddsi_default_qos_publisher_subscriber, sizeof(dds_qos_t));
    EXPECT_EQ(result, 0);
}

TEST(QosConverter, ConvertTopicQosFromHmwToCyclonedds_default)
{
    hmw_ret_t ret;
    dds_qos_t *c_qos = dds_create_qos();
    ret =
        QosConverter::GetInstance()->ConvertTopicQosFromHmwToCyclonedds(HMW_TOPIC_QOS_DEFAULT, c_qos);
    dds_delete_qos(c_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    int result = memcmp(c_qos, &ddsi_default_qos_topic, sizeof(dds_qos_t));
    EXPECT_EQ(result, 0);
}

TEST(QosConverter, ConvertDataWriterQosFromHmwToCyclonedds_default)
{
    hmw_ret_t ret;
    dds_qos_t *c_qos = dds_create_qos();

    ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToCyclonedds(
        HMW_DATAWRITER_QOS_DEFAULT, c_qos);
    dds_delete_qos(c_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    int result = memcmp(c_qos, &ddsi_default_qos_writer, sizeof(dds_qos_t));
    EXPECT_EQ(result, 0);
}

TEST(QosConverter, ConvertDataReaderQosFromHmwToCyclonedds_default)
{
    hmw_ret_t ret;
    dds_qos_t *c_qos = dds_create_qos();

    ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToCyclonedds(
        HMW_DATAREADER_QOS_DEFAULT, c_qos);
    dds_delete_qos(c_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    int result = memcmp(c_qos, &ddsi_default_qos_reader, sizeof(dds_qos_t));
    EXPECT_EQ(result, 0);
}

TEST(QosConverter, ConvertParticipantQosFromHmwToCyclonedds)
{
    hmw_ret_t ret;
    hmw_domain_participant_qos_t h_qos = {0};
    dds_qos_t *c_qos = dds_create_qos();
    // const char* multicast_ip_1 = "239.123.121.1";
    // const char* multicast_ip_2 = "239.111.222.2";
    // const char* unicast_ip_1 = "192.168.131.132";
    // const char* unicast_ip_2 = "192.168.131.145";
    // hmw_locator_t m_locator_1;
    // hmw_locator_t m_locator_2;
    // hmw_locator_t u_locator_1;
    // hmw_locator_t u_locator_2;
    // m_locator_1.kind = HMW_LOCATOR_KIND_UDPv4;
    // m_locator_2.kind = HMW_LOCATOR_KIND_UDPv4;
    // u_locator_1.kind = HMW_LOCATOR_KIND_UDPv4;
    // u_locator_2.kind = HMW_LOCATOR_KIND_UDPv4;
    // memcpy(&m_locator_1.address, multicast_ip_1, strlen(multicast_ip_1));
    // memcpy(&m_locator_2.address, multicast_ip_2, strlen(multicast_ip_2));
    // memcpy(&u_locator_1.address, unicast_ip_1, strlen(unicast_ip_1));
    // memcpy(&u_locator_2.address, unicast_ip_2, strlen(unicast_ip_2));

    INIT_SEQUENCE(octet, &h_qos.user_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 22);

    h_qos.entity_factory.autoenable_created_entities = TRUE;
    h_qos.participant_name = "DefinedParticipant";
    h_qos.localhost_only = TRUE;

    // INIT_SEQUENCE_WITH_CAPACITY(hmw_locator_t, &h_qos.multicast_locator_seq, 5);
    // INIT_SEQUENCE_WITH_CAPACITY(hmw_locator_t, &h_qos.unicast_locator_seq, 5);

    // PUSH_BACK_SEQUENCE(hmw_locator_t, &h_qos.multicast_locator_seq, m_locator_1);
    // PUSH_BACK_SEQUENCE(hmw_locator_t, &h_qos.multicast_locator_seq, m_locator_2);
    // PUSH_BACK_SEQUENCE(hmw_locator_t, &h_qos.unicast_locator_seq, u_locator_1);
    // PUSH_BACK_SEQUENCE(hmw_locator_t, &h_qos.unicast_locator_seq, u_locator_2);

    ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToCyclonedds(&h_qos, c_qos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    uint8_t h_value[2] = {11, 22};
    int result = memcmp(c_qos->user_data.value, (uint8_t *)h_value, c_qos->user_data.length);
    EXPECT_EQ(result, 0);
    EXPECT_EQ(c_qos->entity_factory.autoenable_created_entities, TRUE);

    EXPECT_STREQ(c_qos->entity_name, "DefinedParticipant");

    // EXPECT_EQ(c_qos->transport.use_builtin_transports, false);
// #ifdef __QNXNTO__
//     EXPECT_EQ(c_qos->transport.user_transports.size(), 2);
// #else
//     EXPECT_EQ(c_qos->transport.user_transports.size(), 3);
// #endif
//     EXPECT_EQ(c_qos->wire_protocol.builtin.metatrafficMulticastLocatorList.size(), 2);
//     EXPECT_EQ(c_qos->wire_protocol.default_unicast_locator_list.size(), 2);
//     EXPECT_EQ(c_qos->wire_protocol.builtin.metatrafficUnicastLocatorList.size(), 2);
    dds_delete_qos(c_qos);
}

TEST(QosConverter, ConvertPublisherQosFromHmwToCyclonedds)
{
    hmw_ret_t ret;
    hmw_publisher_qos_t h_qos;
    dds_qos_t *c_qos = dds_create_qos();

    h_qos.presentation.access_scope = HMW_TOPIC_PRESENTATION_QOS;
    h_qos.presentation.coherent_access = TRUE;
    h_qos.presentation.ordered_access = TRUE;
    // TODO: hmw_partition_qos_policy_t
    INIT_SEQUENCE(octet, &h_qos.group_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.group_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.group_data.value, 22);
    h_qos.entity_factory.autoenable_created_entities = TRUE;

    ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToCyclonedds(&h_qos, c_qos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(c_qos->presentation.access_scope, DDS_PRESENTATION_TOPIC);
    EXPECT_EQ(c_qos->presentation.coherent_access, TRUE);
    EXPECT_EQ(c_qos->presentation.ordered_access, TRUE);
    
    uint8_t h_value[2] = {11, 22};
    int result = memcmp(c_qos->group_data.value, (uint8_t *)h_value, c_qos->group_data.length);
    EXPECT_EQ(result, 0);
    
    EXPECT_EQ(c_qos->entity_factory.autoenable_created_entities, TRUE);
    dds_delete_qos(c_qos);
}

TEST(QosConverter, ConvertSubscriberQosFromHmwToCyclonedds)
{
    hmw_ret_t ret;
    hmw_subscriber_qos_t h_qos;
    dds_qos_t *c_qos = dds_create_qos();

    h_qos.presentation.access_scope = HMW_GROUP_PRESENTATION_QOS;
    h_qos.presentation.coherent_access = TRUE;
    h_qos.presentation.ordered_access = TRUE;
    // TODO: hmw_partition_qos_policy_t
    INIT_SEQUENCE(octet, &h_qos.group_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.group_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.group_data.value, 22);
    h_qos.entity_factory.autoenable_created_entities = TRUE;

    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToCyclonedds(&h_qos, c_qos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(c_qos->presentation.access_scope, DDS_PRESENTATION_GROUP);
    EXPECT_EQ(c_qos->presentation.coherent_access, TRUE);
    EXPECT_EQ(c_qos->presentation.ordered_access, TRUE);
    
    uint8_t h_value[2] = {11, 22};
    int result = memcmp(c_qos->group_data.value, (uint8_t *)h_value, c_qos->group_data.length);
    EXPECT_EQ(result, 0);
    
    EXPECT_EQ(c_qos->entity_factory.autoenable_created_entities, TRUE);
    dds_delete_qos(c_qos);
}

TEST(QosConverter, ConvertTopicQosFromHmwToCyclonedds)
{
    hmw_ret_t ret;
    hmw_topic_qos_t h_qos;
    dds_qos_t *c_qos = dds_create_qos();

    INIT_SEQUENCE(octet, &h_qos.topic_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.topic_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.topic_data.value, 22);
    h_qos.durability.kind = HMW_TRANSIENT_LOCAL_DURABILITY_QOS;
    h_qos.durability_service.service_cleanup_delay.sec = 111;
    h_qos.durability_service.service_cleanup_delay.nanosec = 222;
    h_qos.durability_service.history_kind = HMW_KEEP_ALL_HISTORY_QOS;
    h_qos.durability_service.history_depth = 111;
    h_qos.durability_service.max_samples = 222;
    h_qos.durability_service.max_instances = 333;
    h_qos.durability_service.max_samples_per_instance = 444;
    h_qos.deadline.period.sec = 555;
    h_qos.deadline.period.nanosec = 666;
    h_qos.latency_budget.duration.sec = 777;
    h_qos.latency_budget.duration.nanosec = 888;
    h_qos.liveliness.kind = HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
    h_qos.liveliness.lease_duration.sec = 111;
    h_qos.liveliness.lease_duration.nanosec = 222;
    h_qos.reliability.kind = HMW_RELIABLE_RELIABILITY_QOS;
    h_qos.reliability.max_blocking_time.sec = 333;
    h_qos.reliability.max_blocking_time.nanosec = 444;
    h_qos.destination_order.kind = HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
    h_qos.history.kind = HMW_KEEP_ALL_HISTORY_QOS;
    h_qos.history.depth = 555;
    h_qos.resource_limits.max_samples = 666;
    h_qos.resource_limits.max_instances = 777;
    h_qos.resource_limits.max_samples_per_instance = 888;
    h_qos.transport_priority.value = 3;
    h_qos.lifespan.duration.sec = 111;
    h_qos.lifespan.duration.nanosec = 222;
    h_qos.ownership.kind = HMW_EXCLUSIVE_OWNERSHIP_QOS;

    ret = QosConverter::GetInstance()->ConvertTopicQosFromHmwToCyclonedds(&h_qos, c_qos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);

    uint8_t h_value[2] = {11, 22};
    int result = memcmp(c_qos->topic_data.value, (uint8_t *)h_value, c_qos->topic_data.length);
    EXPECT_EQ(result, 0);

    EXPECT_EQ(c_qos->durability.kind, DDS_DURABILITY_TRANSIENT_LOCAL);
    
    EXPECT_EQ(c_qos->durability_service.service_cleanup_delay / 1000000000, 111);
    EXPECT_EQ(c_qos->durability_service.service_cleanup_delay % 1000000000, 222);
    EXPECT_EQ(c_qos->durability_service.history.kind, DDS_HISTORY_KEEP_ALL);
    EXPECT_EQ(c_qos->durability_service.history.depth, 111);
    EXPECT_EQ(c_qos->durability_service.resource_limits.max_samples, 222);
    EXPECT_EQ(c_qos->durability_service.resource_limits.max_instances, 333);
    EXPECT_EQ(c_qos->durability_service.resource_limits.max_samples_per_instance, 444);

    EXPECT_EQ(c_qos->deadline.deadline / 1000000000, 555);
    EXPECT_EQ(c_qos->deadline.deadline % 1000000000, 666);

    EXPECT_EQ(c_qos->latency_budget.duration / 1000000000, 777);
    EXPECT_EQ(c_qos->latency_budget.duration % 1000000000, 888);

    EXPECT_EQ(c_qos->liveliness.kind, DDS_LIVELINESS_MANUAL_BY_PARTICIPANT);
    EXPECT_EQ(c_qos->liveliness.lease_duration / 1000000000, 111);
    EXPECT_EQ(c_qos->liveliness.lease_duration % 1000000000, 222);
    
    EXPECT_EQ(c_qos->reliability.kind, DDS_RELIABILITY_RELIABLE);
    EXPECT_EQ(c_qos->reliability.max_blocking_time / 1000000000, 333);
    EXPECT_EQ(c_qos->reliability.max_blocking_time % 1000000000, 444);
    
    EXPECT_EQ(c_qos->destination_order.kind, DDS_DESTINATIONORDER_BY_SOURCE_TIMESTAMP);

    EXPECT_EQ(c_qos->history.kind, DDS_HISTORY_KEEP_ALL);
    EXPECT_EQ(c_qos->history.depth, 555);

    EXPECT_EQ(c_qos->resource_limits.max_samples, 666);
    EXPECT_EQ(c_qos->resource_limits.max_instances, 777);
    EXPECT_EQ(c_qos->resource_limits.max_samples_per_instance, 888);

    EXPECT_EQ(c_qos->transport_priority.value, 3);

    EXPECT_EQ(c_qos->lifespan.duration / 1000000000, 111);
    EXPECT_EQ(c_qos->lifespan.duration % 1000000000, 222);

    EXPECT_EQ(c_qos->ownership.kind, DDS_OWNERSHIP_EXCLUSIVE);
    dds_delete_qos(c_qos);
}

TEST(QosConverter, ConvertDataWriterQosFromHmwToCyclonedds)
{
    hmw_ret_t ret;
    hmw_datawriter_qos_t h_qos;
    dds_qos_t *c_qos = dds_create_qos();

    h_qos.durability.kind = HMW_TRANSIENT_LOCAL_DURABILITY_QOS;
    h_qos.durability_service.service_cleanup_delay.sec = 111;
    h_qos.durability_service.service_cleanup_delay.nanosec = 222;
    h_qos.durability_service.history_kind = HMW_KEEP_ALL_HISTORY_QOS;
    h_qos.durability_service.history_depth = 111;
    h_qos.durability_service.max_samples = 222;
    h_qos.durability_service.max_instances = 333;
    h_qos.durability_service.max_samples_per_instance = 444;
    h_qos.deadline.period.sec = 555;
    h_qos.deadline.period.nanosec = 666;
    h_qos.latency_budget.duration.sec = 777;
    h_qos.latency_budget.duration.nanosec = 888;
    h_qos.liveliness.kind = HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
    h_qos.liveliness.lease_duration.sec = 111;
    h_qos.liveliness.lease_duration.nanosec = 222;
    h_qos.reliability.kind = HMW_RELIABLE_RELIABILITY_QOS;
    h_qos.reliability.max_blocking_time.sec = 333;
    h_qos.reliability.max_blocking_time.nanosec = 444;
    h_qos.destination_order.kind = HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
    h_qos.history.kind = HMW_KEEP_ALL_HISTORY_QOS;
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
    h_qos.ownership.kind = HMW_EXCLUSIVE_OWNERSHIP_QOS;
    h_qos.ownership_strength.value = 4;
    h_qos.writer_data_lifecycle.autodispose_unregistered_instances = 5;

    ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToCyclonedds(&h_qos, c_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    EXPECT_EQ(c_qos->durability.kind, DDS_DURABILITY_TRANSIENT_LOCAL);

    EXPECT_EQ(c_qos->durability_service.service_cleanup_delay / 1000000000, 111);
    EXPECT_EQ(c_qos->durability_service.service_cleanup_delay % 1000000000, 222);
    EXPECT_EQ(c_qos->durability_service.history.kind, DDS_HISTORY_KEEP_ALL);
    EXPECT_EQ(c_qos->durability_service.history.depth, 111);
    EXPECT_EQ(c_qos->durability_service.resource_limits.max_samples, 222);
    EXPECT_EQ(c_qos->durability_service.resource_limits.max_instances, 333);
    EXPECT_EQ(c_qos->durability_service.resource_limits.max_samples_per_instance, 444);

    EXPECT_EQ(c_qos->deadline.deadline, uint64_t(555) * 1000000000 + 666);

    EXPECT_EQ(c_qos->latency_budget.duration, uint64_t(777) * 1000000000 + 888);

    EXPECT_EQ(c_qos->liveliness.kind, DDS_LIVELINESS_MANUAL_BY_PARTICIPANT);
    EXPECT_EQ(c_qos->liveliness.lease_duration, uint64_t(111) * 1000000000 + 222);
    
    EXPECT_EQ(c_qos->reliability.kind, DDS_RELIABILITY_RELIABLE);
    EXPECT_EQ(c_qos->reliability.max_blocking_time, uint64_t(333) * 1000000000 + 444);

    EXPECT_EQ(c_qos->destination_order.kind, DDS_DESTINATIONORDER_BY_SOURCE_TIMESTAMP);

    EXPECT_EQ(c_qos->history.kind, DDS_HISTORY_KEEP_ALL);
    EXPECT_EQ(c_qos->history.depth, 555);

    EXPECT_EQ(c_qos->resource_limits.max_samples, 666);
    EXPECT_EQ(c_qos->resource_limits.max_instances, 777);
    EXPECT_EQ(c_qos->resource_limits.max_samples_per_instance, 888);

    EXPECT_EQ(c_qos->transport_priority.value, 3);

    EXPECT_EQ(c_qos->lifespan.duration, uint64_t(111) * 1000000000 + 222);
    
    uint8_t h_value[2] = {11, 22};
    int result = memcmp(c_qos->user_data.value, (uint8_t *)h_value, c_qos->user_data.length);
    EXPECT_EQ(result, 0);

    EXPECT_EQ(c_qos->ownership.kind, DDS_OWNERSHIP_EXCLUSIVE);
    EXPECT_EQ(c_qos->ownership_strength.value, 4);

    EXPECT_EQ(c_qos->writer_data_lifecycle.autodispose_unregistered_instances, 5);
    dds_delete_qos(c_qos);
}

TEST(QosConverter, ConvertDataReaderQosFromHmwToCyclonedds)
{
    hmw_ret_t ret;
    hmw_datareader_qos_t h_qos;
    dds_qos_t *c_qos = dds_create_qos();

    h_qos.durability.kind = HMW_TRANSIENT_LOCAL_DURABILITY_QOS;
    h_qos.deadline.period.sec = 555;
    h_qos.deadline.period.nanosec = 666;
    h_qos.latency_budget.duration.sec = 777;
    h_qos.latency_budget.duration.nanosec = 888;
    h_qos.liveliness.kind = HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
    h_qos.liveliness.lease_duration.sec = 111;
    h_qos.liveliness.lease_duration.nanosec = 222;
    h_qos.reliability.kind = HMW_RELIABLE_RELIABILITY_QOS;
    h_qos.reliability.max_blocking_time.sec = 333;
    h_qos.reliability.max_blocking_time.nanosec = 444;
    h_qos.destination_order.kind = HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS;
    h_qos.history.kind = HMW_KEEP_ALL_HISTORY_QOS;
    h_qos.history.depth = 555;
    h_qos.resource_limits.max_samples = 666;
    h_qos.resource_limits.max_instances = 777;
    h_qos.resource_limits.max_samples_per_instance = 888;
    INIT_SEQUENCE(octet, &h_qos.user_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 22);
    h_qos.ownership.kind = HMW_EXCLUSIVE_OWNERSHIP_QOS;
    h_qos.time_based_filter.minimum_separation.sec = 11;
    h_qos.time_based_filter.minimum_separation.nanosec = 22;
    h_qos.reader_data_lifecycle.autopurge_nowriter_samples_delay.sec = 33;
    h_qos.reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec = 44;
    h_qos.reader_data_lifecycle.autopurge_disposed_samples_delay.sec = 55;
    h_qos.reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec = 66;

    ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToCyclonedds(&h_qos, c_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    EXPECT_EQ(c_qos->durability.kind, DDS_DURABILITY_TRANSIENT_LOCAL);

    EXPECT_EQ(c_qos->deadline.deadline, uint64_t(555) * 1000000000 + 666);

    EXPECT_EQ(c_qos->latency_budget.duration, uint64_t(777) * 1000000000 + 888);

    EXPECT_EQ(c_qos->liveliness.kind, DDS_LIVELINESS_MANUAL_BY_PARTICIPANT);
    EXPECT_EQ(c_qos->liveliness.lease_duration, uint64_t(111) * 1000000000 + 222);

    EXPECT_EQ(c_qos->reliability.kind, DDS_RELIABILITY_RELIABLE);
    EXPECT_EQ(c_qos->reliability.max_blocking_time, uint64_t(333) * 1000000000 + 444);

    EXPECT_EQ(c_qos->destination_order.kind, DDS_DESTINATIONORDER_BY_SOURCE_TIMESTAMP);

    EXPECT_EQ(c_qos->history.kind, DDS_HISTORY_KEEP_ALL);
    EXPECT_EQ(c_qos->history.depth, 555);

    EXPECT_EQ(c_qos->resource_limits.max_samples, 666);
    EXPECT_EQ(c_qos->resource_limits.max_instances, 777);
    EXPECT_EQ(c_qos->resource_limits.max_samples_per_instance, 888);

    uint8_t h_value[2] = {11, 22};
    int result = memcmp(c_qos->user_data.value, (uint8_t *)h_value, c_qos->user_data.length);
    EXPECT_EQ(result, 0);

    EXPECT_EQ(c_qos->ownership.kind, DDS_OWNERSHIP_EXCLUSIVE);

    EXPECT_EQ(c_qos->time_based_filter.minimum_separation, uint64_t(11) * 1000000000 + 22);

    EXPECT_EQ(c_qos->reader_data_lifecycle.autopurge_nowriter_samples_delay, uint64_t(33) * 1000000000 + 44);
    EXPECT_EQ(c_qos->reader_data_lifecycle.autopurge_disposed_samples_delay, uint64_t(55) * 1000000000 + 66);
    dds_delete_qos(c_qos);
}
