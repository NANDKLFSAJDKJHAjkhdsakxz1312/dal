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
#include "hmw/config_loader.h"
#include "hmw/qos_policy.h"
#include "hmw_fastdds/converter/QosConverter.hpp"
#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>
#include "test_config_loader_resource/HelloWorldPubSubTypes.h"

using namespace eprosima::fastdds::dds;

TEST(config_loader_participant_qos_policy_check, test_config_loader)
{
    hmw_ret_t ret = HMW_RETCODE_ERROR;
    ret = hmw_load_config_from_path("test_config_loader_profiles.xml", nullptr);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    DomainParticipantQos participant_qos;
    DomainParticipantFactory::get_instance()->get_participant_qos_from_profile(
        "participant_profile_01",
        participant_qos);

    EXPECT_EQ(participant_qos.name(), "TestParticipant_01");
    EXPECT_EQ(participant_qos.transport().send_socket_buffer_size, 8192);
    EXPECT_EQ(participant_qos.transport().listen_socket_buffer_size, 1024);
    EXPECT_EQ(participant_qos.wire_protocol().builtin.discovery_config.discoveryProtocol,
        eprosima::fastrtps::rtps::DiscoveryProtocol_t::SIMPLE);
    EXPECT_EQ(
        participant_qos.wire_protocol().builtin.discovery_config.use_SIMPLE_EndpointDiscoveryProtocol,
        true);
    EXPECT_EQ(
        participant_qos.wire_protocol().builtin.discovery_config.m_simpleEDP.use_PublicationReaderANDSubscriptionWriter,
        true);
    EXPECT_EQ(
        participant_qos.wire_protocol().builtin.discovery_config.m_simpleEDP.use_PublicationReaderANDSubscriptionWriter,
        true);
    EXPECT_EQ(participant_qos.wire_protocol().builtin.discovery_config.leaseDuration.seconds, 12);
    EXPECT_EQ(participant_qos.wire_protocol().builtin.discovery_config.leaseDuration_announcementperiod.seconds, 3);
    EXPECT_EQ(participant_qos.wire_protocol().port.domainIDGain, 100);
    EXPECT_EQ(participant_qos.wire_protocol().port.portBase, 20000);

    EXPECT_EQ(participant_qos.wire_protocol().default_unicast_locator_list.size(), 1);
    EXPECT_EQ(participant_qos.wire_protocol().builtin.metatrafficMulticastLocatorList.size(), 2);
    EXPECT_EQ(participant_qos.wire_protocol().builtin.metatrafficMulticastLocatorList.isValid(), true);
    EXPECT_EQ(participant_qos.wire_protocol().builtin.metatrafficUnicastLocatorList.size(), 2);
    EXPECT_EQ(participant_qos.wire_protocol().builtin.metatrafficUnicastLocatorList.isValid(), true);
}

TEST(config_loader_writer_reader_qos_policy_check, test_config_loader)
{
    hmw_ret_t ret = HMW_RETCODE_ERROR;
    DomainParticipant* participant_;
    Publisher* publisher_;
    Subscriber* subscriber_;
    Topic* topic_;
    DataWriterQos writer_qos;
    DataReaderQos reader_qos;
    TypeSupport* type_ = new TypeSupport(new HelloWorldPubSubType());

    ret = hmw_load_config_from_path("test_config_loader_profiles.xml", nullptr);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    DomainParticipantQos participantQos;
    participant_ =
        DomainParticipantFactory::get_instance()->create_participant(0, participantQos);
    EXPECT_NE(participant_, nullptr);

    type_->register_type(participant_);
    topic_ = participant_->create_topic("HelloWorldTopic", "HelloWorld", TOPIC_QOS_DEFAULT);
    EXPECT_NE(topic_, nullptr);

    publisher_ = participant_->create_publisher(PUBLISHER_QOS_DEFAULT, nullptr);
    EXPECT_NE(publisher_, nullptr);
    subscriber_ = participant_->create_subscriber(SUBSCRIBER_QOS_DEFAULT, nullptr);
    EXPECT_NE(subscriber_, nullptr);

    publisher_->get_datawriter_qos_from_profile("datawriter_profile_01", writer_qos);
    subscriber_->get_datareader_qos_from_profile("datareader_profile_01", reader_qos);

    EXPECT_EQ(writer_qos.resource_limits().max_samples, 10000);
    EXPECT_EQ(writer_qos.history().depth, 2);

    EXPECT_EQ(writer_qos.history().kind, eprosima::fastrtps::KEEP_LAST_HISTORY_QOS);
    EXPECT_EQ(writer_qos.durability().kind, eprosima::fastrtps::VOLATILE_DURABILITY_QOS);

    EXPECT_EQ(writer_qos.publish_mode().kind, eprosima::fastrtps::ASYNCHRONOUS_PUBLISH_MODE);
    EXPECT_EQ(writer_qos.endpoint().history_memory_policy,
        eprosima::fastrtps::rtps::MemoryManagementPolicy::DYNAMIC_RESERVE_MEMORY_MODE);

    EXPECT_EQ(writer_qos.reliable_writer_qos().times.heartbeatPeriod.seconds, 1);
    EXPECT_EQ(writer_qos.reliable_writer_qos().times.heartbeatPeriod.nanosec, 0);

    EXPECT_STREQ(writer_qos.publish_mode().flow_controller_name, "my_flow_controller");

    EXPECT_EQ(reader_qos.durability().kind, eprosima::fastrtps::VOLATILE_DURABILITY_QOS);
    EXPECT_EQ(reader_qos.history().depth, 2);
    EXPECT_EQ(reader_qos.resource_limits().max_samples, 10000);
    EXPECT_EQ(reader_qos.endpoint().history_memory_policy,
        eprosima::fastrtps::rtps::MemoryManagementPolicy::DYNAMIC_RESERVE_MEMORY_MODE);

    participant_->delete_topic(topic_);
    participant_->delete_publisher(publisher_);
    participant_->delete_subscriber(subscriber_);
    DomainParticipantFactory::get_instance()->delete_participant(participant_);
}

TEST(config_loader_flow_controller_check, test_config_loader)
{
    hmw_ret_t ret = HMW_RETCODE_ERROR;
    DomainParticipant* participant_;

    ret = hmw_load_config_from_path("test_config_loader_profiles.xml", nullptr);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    hmw_domain_participant_qos_t* hqos = create_default_participant_qos();
    DomainParticipantQos participantQos;

    auto converter = QosConverter::GetInstance();
    ret = converter->ConvertParticipantQosFromHmwToFastdds(hqos, &participantQos);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_EQ(participantQos.flow_controllers().size(), 1);

    auto flow_controller = participantQos.flow_controllers()[0];
    EXPECT_STREQ(flow_controller->name, "my_flow_controller");
    EXPECT_EQ(flow_controller->scheduler,
        eprosima::fastdds::rtps::FlowControllerSchedulerPolicy::HIGH_PRIORITY);
    EXPECT_EQ(flow_controller->max_bytes_per_period, 117464);
    EXPECT_EQ(flow_controller->period_ms, 10);

}
