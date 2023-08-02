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
#include "hmw_rticonnextdds/converter/QosConverter.hpp"

TEST(ConvertParticipantQosFromHmwToRtidds_default, QosConverter)
{
    hmw_ret_t ret;
    DDS_DomainParticipantQos r_qos, r_qos_stub;
    memcpy(&r_qos_stub, &r_qos, sizeof(DDS_DomainParticipantQos));
    ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToRtidds(
        HMW_PARTICIPANT_QOS_DEFAULT, &r_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
}

TEST(ConvertPublisherQosFromHmwToRtidds_default, QosConverter)
{
    hmw_ret_t ret;
    DDS_PublisherQos r_qos;
    ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToRtidds(
        HMW_PUBLISHER_QOS_DEFAULT, &r_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
}

TEST(ConvertSubscriberQosFromHmwToRtidds_default, QosConverter)
{
    hmw_ret_t ret;
    DDS_SubscriberQos r_qos;
    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToRtidds(
        HMW_SUBSCRIBER_QOS_DEFAULT, &r_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
}

TEST(ConvertTopicQosFromHmwToRtidds_default, QosConverter)
{
    hmw_ret_t ret;
    DDS_TopicQos r_qos;
    ret =
        QosConverter::GetInstance()->ConvertTopicQosFromHmwToRtidds(HMW_TOPIC_QOS_DEFAULT, &r_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
}

TEST(ConvertDataWriterQosFromHmwToRtidds_default, QosConverter)
{
    hmw_ret_t ret;
    DDS_DataWriterQos r_qos;

    ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToRtidds(
        HMW_DATAWRITER_QOS_DEFAULT, &r_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
}

TEST(ConvertDataReaderQosFromHmwToRtidds_default, QosConverter)
{
    hmw_ret_t ret;
    DDS_DataReaderQos r_qos;

    ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToRtidds(
        HMW_DATAREADER_QOS_DEFAULT, &r_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
}

TEST(ConvertParticipantQosFromHmwToRtidds, QosConverter)
{
    hmw_ret_t ret;
    hmw_domain_participant_qos_t h_qos = {0};
    DDS_DomainParticipantQos r_qos;

    INIT_SEQUENCE(octet, &h_qos.user_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.user_data.value, 22);

    h_qos.entity_factory.autoenable_created_entities = HMW_TRUE;
    h_qos.participant_name = "DefinedParticipant";
    h_qos.localhost_only = HMW_TRUE;

    ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToRtidds(&h_qos, &r_qos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    uint8_t h_value[2] = {11, 22};
    uint8_t r_value[2] = {0};
    // r_qos.user_data.value.to_array(r_value, 2);
    DDS_OctetSeq_to_array(&r_qos.user_data.value, r_value, 2);
    int result = memcmp(r_value, h_value, 2);
    EXPECT_EQ(result, 0);
    EXPECT_EQ(r_qos.entity_factory.autoenable_created_entities, HMW_TRUE);

    EXPECT_STREQ(r_qos.participant_name.name, "DefinedParticipant");
}

TEST(ConvertPublisherQosFromHmwToRtidds, QosConverter)
{
    hmw_ret_t ret;
    hmw_publisher_qos_t *h_qos = create_default_publisher_qos();
    DDS_PublisherQos r_qos;

    h_qos->presentation.access_scope = HMW_TOPIC_PRESENTATION_QOS;
    h_qos->presentation.coherent_access = HMW_TRUE;
    h_qos->presentation.ordered_access = HMW_TRUE;
    // TODO: hmw_partition_qos_policy_t
    INIT_SEQUENCE(octet, &h_qos->group_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos->group_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos->group_data.value, 22);
    h_qos->entity_factory.autoenable_created_entities = HMW_TRUE;

    ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToRtidds(h_qos, &r_qos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(r_qos.presentation.access_scope, DDS_TOPIC_PRESENTATION_QOS);
    EXPECT_EQ(r_qos.presentation.coherent_access, HMW_TRUE);
    EXPECT_EQ(r_qos.presentation.ordered_access, HMW_TRUE);

    uint8_t h_value[2] = {11, 22};
    uint8_t r_value[2]= {0};
    // r_qos.group_data.value.to_array(r_value, 2);
    DDS_OctetSeq_to_array(&r_qos.group_data.value, r_value, 2);
    int result = memcmp(r_value, h_value, 2);
    EXPECT_EQ(result, 0);

    EXPECT_EQ(r_qos.entity_factory.autoenable_created_entities, HMW_TRUE);
    delete_publisher_qos(h_qos);
}

TEST(ConvertSubscriberQosFromHmwToRtidds, QosConverter)
{
    hmw_ret_t ret;
    hmw_subscriber_qos_t h_qos;
    memset(&h_qos, 0, sizeof(hmw_subscriber_qos_t));    // if h_qos allocate in stack, then must be zero. it's a cave.
    DDS_SubscriberQos r_qos;

    h_qos.presentation.access_scope = HMW_GROUP_PRESENTATION_QOS;
    h_qos.presentation.coherent_access = HMW_TRUE;
    h_qos.presentation.ordered_access = HMW_TRUE;
    // TODO: hmw_partition_qos_policy_t
    INIT_SEQUENCE(octet, &h_qos.group_data.value);
    PUSH_BACK_SEQUENCE(octet, &h_qos.group_data.value, 11);
    PUSH_BACK_SEQUENCE(octet, &h_qos.group_data.value, 22);
    h_qos.entity_factory.autoenable_created_entities = HMW_TRUE;

    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToRtidds(&h_qos, &r_qos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(r_qos.presentation.access_scope, DDS_GROUP_PRESENTATION_QOS);
    EXPECT_EQ(r_qos.presentation.coherent_access, HMW_TRUE);
    EXPECT_EQ(r_qos.presentation.ordered_access, HMW_TRUE);

    uint8_t h_value[2] = {11, 22};
    uint8_t r_value[2] = {0};
    // r_qos.group_data.value.to_array(r_value, 2);
    DDS_OctetSeq_to_array(&r_qos.group_data.value, r_value, 2);
    int result = memcmp(r_value, h_value, 2);
    EXPECT_EQ(result, 0);

    EXPECT_EQ(r_qos.entity_factory.autoenable_created_entities, HMW_TRUE);
}

TEST(ConvertTopicQosFromHmwToRtidds, QosConverter)
{
    hmw_ret_t ret;
    hmw_topic_qos_t h_qos;
    DDS_TopicQos r_qos;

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

    ret = QosConverter::GetInstance()->ConvertTopicQosFromHmwToRtidds(&h_qos, &r_qos);

    EXPECT_EQ(ret, HMW_RETCODE_OK);

    uint8_t h_value[2] = {11, 22};
    uint8_t r_value[2] = {0};
    // r_qos.topic_data.value.to_array(r_value, 2);
    DDS_OctetSeq_to_array(&r_qos.topic_data.value, r_value, 2);
    int result = memcmp(r_value, (uint8_t *)h_value, 2);
    EXPECT_EQ(result, 0);

    EXPECT_EQ(r_qos.durability.kind, DDS_TRANSIENT_LOCAL_DURABILITY_QOS);

    EXPECT_EQ(r_qos.durability_service.service_cleanup_delay.sec, 111);
    EXPECT_EQ(r_qos.durability_service.service_cleanup_delay.nanosec, 222);
    EXPECT_EQ(r_qos.durability_service.history_kind, DDS_KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(r_qos.durability_service.history_depth, 111);
    EXPECT_EQ(r_qos.durability_service.max_samples, 222);
    EXPECT_EQ(r_qos.durability_service.max_instances, 333);
    EXPECT_EQ(r_qos.durability_service.max_samples_per_instance, 444);

    EXPECT_EQ(r_qos.deadline.period.sec, 555);
    EXPECT_EQ(r_qos.deadline.period.nanosec, 666);

    EXPECT_EQ(r_qos.latency_budget.duration.sec, 777);
    EXPECT_EQ(r_qos.latency_budget.duration.nanosec, 888);

    EXPECT_EQ(r_qos.liveliness.kind, DDS_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
    EXPECT_EQ(r_qos.liveliness.lease_duration.sec, 111);
    EXPECT_EQ(r_qos.liveliness.lease_duration.nanosec, 222);

    EXPECT_EQ(r_qos.reliability.kind, DDS_RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(r_qos.reliability.max_blocking_time.sec, 333);
    EXPECT_EQ(r_qos.reliability.max_blocking_time.nanosec, 444);

    EXPECT_EQ(r_qos.destination_order.kind, DDS_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS);

    EXPECT_EQ(r_qos.history.kind, DDS_KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(r_qos.history.depth, 555);

    EXPECT_EQ(r_qos.resource_limits.max_samples, 666);
    EXPECT_EQ(r_qos.resource_limits.max_instances, 777);
    EXPECT_EQ(r_qos.resource_limits.max_samples_per_instance, 888);

    EXPECT_EQ(r_qos.transport_priority.value, 3);

    EXPECT_EQ(r_qos.lifespan.duration.sec, 111);
    EXPECT_EQ(r_qos.lifespan.duration.nanosec, 222);

    EXPECT_EQ(r_qos.ownership.kind, DDS_EXCLUSIVE_OWNERSHIP_QOS);
}

TEST(ConvertDataWriterQosFromHmwToRtidds, QosConverter)
{
    hmw_ret_t ret;
    hmw_datawriter_qos_t h_qos;
    DDS_DataWriterQos r_qos;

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

    ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToRtidds(&h_qos, &r_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    EXPECT_EQ(r_qos.durability.kind, DDS_TRANSIENT_LOCAL_DURABILITY_QOS);

    EXPECT_EQ(r_qos.durability_service.service_cleanup_delay.sec, 111);
    EXPECT_EQ(r_qos.durability_service.service_cleanup_delay.nanosec, 222);
    EXPECT_EQ(r_qos.durability_service.history_kind, DDS_KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(r_qos.durability_service.history_depth, 111);
    EXPECT_EQ(r_qos.durability_service.max_samples, 222);
    EXPECT_EQ(r_qos.durability_service.max_instances, 333);
    EXPECT_EQ(r_qos.durability_service.max_samples_per_instance, 444);

    EXPECT_EQ(r_qos.deadline.period.sec, 555);
    EXPECT_EQ(r_qos.deadline.period.nanosec, 666);

    EXPECT_EQ(r_qos.latency_budget.duration.sec, 777);
    EXPECT_EQ(r_qos.latency_budget.duration.nanosec, 888);

    EXPECT_EQ(r_qos.liveliness.kind, DDS_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
    EXPECT_EQ(r_qos.liveliness.lease_duration.sec, 111);
    EXPECT_EQ(r_qos.liveliness.lease_duration.nanosec, 222);

    EXPECT_EQ(r_qos.reliability.kind, DDS_RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(r_qos.reliability.max_blocking_time.sec, 333);
    EXPECT_EQ(r_qos.reliability.max_blocking_time.nanosec, 444);

    EXPECT_EQ(r_qos.destination_order.kind, DDS_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS);

    EXPECT_EQ(r_qos.history.kind, DDS_KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(r_qos.history.depth, 555);

    EXPECT_EQ(r_qos.resource_limits.max_samples, 666);
    EXPECT_EQ(r_qos.resource_limits.max_instances, 777);
    EXPECT_EQ(r_qos.resource_limits.max_samples_per_instance, 888);

    EXPECT_EQ(r_qos.transport_priority.value, 3);

    EXPECT_EQ(r_qos.lifespan.duration.sec, 111);
    EXPECT_EQ(r_qos.lifespan.duration.nanosec, 222);

    uint8_t h_value[2] = {11, 22};
    uint8_t r_value[2] = {0};
    // r_qos.user_data.value.to_array(r_value, 2);
    DDS_OctetSeq_to_array(&r_qos.user_data.value, r_value, 2);
    int result = memcmp(r_value, h_value, 2);
    EXPECT_EQ(result, 0);

    EXPECT_EQ(r_qos.ownership.kind, DDS_EXCLUSIVE_OWNERSHIP_QOS);
    EXPECT_EQ(r_qos.ownership_strength.value, 4);

    EXPECT_EQ(r_qos.writer_data_lifecycle.autodispose_unregistered_instances, 5);
}

TEST(ConvertDataReaderQosFromHmwToRtidds, QosConverter)
{
    hmw_ret_t ret;
    hmw_datareader_qos_t h_qos;
    DDS_DataReaderQos r_qos;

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

    ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToRtidds(&h_qos, &r_qos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    EXPECT_EQ(r_qos.durability.kind, DDS_TRANSIENT_LOCAL_DURABILITY_QOS);

    EXPECT_EQ(r_qos.deadline.period.sec, 555);
    EXPECT_EQ(r_qos.deadline.period.nanosec, 666);

    EXPECT_EQ(r_qos.latency_budget.duration.sec, 777);
    EXPECT_EQ(r_qos.latency_budget.duration.nanosec, 888);

    EXPECT_EQ(r_qos.liveliness.kind, DDS_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
    EXPECT_EQ(r_qos.liveliness.lease_duration.sec, 111);
    EXPECT_EQ(r_qos.liveliness.lease_duration.nanosec, 222);

    EXPECT_EQ(r_qos.reliability.kind, DDS_RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(r_qos.reliability.max_blocking_time.sec, 333);
    EXPECT_EQ(r_qos.reliability.max_blocking_time.nanosec, 444);

    EXPECT_EQ(r_qos.destination_order.kind, DDS_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS);

    EXPECT_EQ(r_qos.history.kind, DDS_KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(r_qos.history.depth, 555);

    EXPECT_EQ(r_qos.resource_limits.max_samples, 666);
    EXPECT_EQ(r_qos.resource_limits.max_instances, 777);
    EXPECT_EQ(r_qos.resource_limits.max_samples_per_instance, 888);

    uint8_t h_value[2] = {11, 22};
    uint8_t r_value[2] = {0};
    // r_qos.user_data.value.to_array(r_value, 2);
    DDS_OctetSeq_to_array(&r_qos.user_data.value, r_value, 2);
    int result = memcmp(r_value, h_value, 2);
    EXPECT_EQ(result, 0);

    EXPECT_EQ(r_qos.ownership.kind, DDS_EXCLUSIVE_OWNERSHIP_QOS);

    EXPECT_EQ(r_qos.time_based_filter.minimum_separation.sec, 11);
    EXPECT_EQ(r_qos.time_based_filter.minimum_separation.nanosec, 22);

    EXPECT_EQ(r_qos.reader_data_lifecycle.autopurge_nowriter_samples_delay.sec, 33);
    EXPECT_EQ(r_qos.reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec, 44);
    EXPECT_EQ(r_qos.reader_data_lifecycle.autopurge_disposed_samples_delay.sec, 55);
    EXPECT_EQ(r_qos.reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec, 66);
}
