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
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/domain/DomainParticipantFactory.hpp>

using namespace eprosima::fastdds::dds;

TEST(config_loader_qos_policy_check, test_config_loader)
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
