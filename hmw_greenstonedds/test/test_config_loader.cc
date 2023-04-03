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
#include <dcps/domain/DomainParticipantFactory.h>
#include <dcps/domain/DomainParticipant.h>
#include <dcps/sub/Subscriber.h>
#include <dcps/pub/Publisher.h>
#include <dcps/core/TypeSupport.h>
#include "hmw/config_loader.h"
#include "hmw/qos_policy.h"
#include "hmw/topic.h"
#include "hmw/config_loader.h"
#include "hmw_greenstonedds/converter/QosConverter.hpp"
#include "hmw_greenstonedds/hmw/ValueFromJsonConfig.hpp"
#include "data_type/HelloWorldTopicDataType.h"

using namespace DDS;
using namespace dds::core;
using namespace dds::domain;
using namespace dds::pub;
using namespace dds::sub;
using namespace dds::topic;

static GsddsConfig gs_conf = {.participant_qos_conf_name = "participant_pub_cfg",
                              .publisher_qos_conf_name = "publisher_cfg",
                              .subscriber_qos_conf_name = "subscriber_cfg",
                              .writer_qos_conf_name = "writer_cfg",
                              .reader_qos_conf_name = "reader_cfg",
                              .topic_qos_name = "topic_cfg"};

TEST(config_loader_participant_qos_policy_check, test_config_loader)
{
    hmw_ret_t ret = HMW_RETCODE_ERROR;

    ret = hmw_load_config_from_path("config.json", &gs_conf);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    EXPECT_NE(gs_conf.participant_qos, nullptr);

    Locator_t g_locator(LOCATOR_KIND_UDPv4, 0, (octet*)"192.168.125.118");
    EXPECT_EQ(gs_conf.participant_qos->rtps_participant_attributes.spdpAttributes
                  .metatrafficUnicastLocatorList.size(),
              1);
    EXPECT_EQ(gs_conf.participant_qos->rtps_participant_attributes.spdpAttributes
                  .metatrafficUnicastLocatorList.front(),
              g_locator);
    EXPECT_EQ(gs_conf.participant_qos->rtps_participant_attributes.spdpAttributes.domainId, 113);
    EXPECT_EQ(gs_conf.participant_qos->rtps_participant_attributes.participantID, 20);
    EXPECT_EQ(gs_conf.participant_qos->rtps_participant_attributes.heartbeatPeriod, 4);
    EXPECT_EQ(gs_conf.participant_qos->rtps_participant_attributes.recvMode, 0);
    EXPECT_EQ(gs_conf.participant_qos->rtps_participant_attributes.useWLP, false);
    EXPECT_EQ(gs_conf.participant_qos->rtps_participant_attributes.useWLP, false);
}

TEST(config_loader_writer_reader_qos_policy_check, test_config_loader)
{
    DomainParticipant* participant_ = DomainParticipantFactory::get_instance()->create_participant(
        113, *(gs_conf.participant_qos), nullptr, DDS::AllStatusMask);
    EXPECT_NE(participant_, nullptr);

    HelloWorldTopicDataType* helloType = new HelloWorldTopicDataType();
    EXPECT_NE(helloType, nullptr);

    std::string type_name = "HelloWorldTopicDataType";
    helloType->register_type(participant_, type_name);
    EXPECT_NE(gs_conf.topic_qos, nullptr);
    Topic* topic_ = participant_->create_topic(
        "HelloWorldTopic", "HelloWorldTopicDataType", *gs_conf.topic_qos);
    EXPECT_NE(topic_, nullptr);

    EXPECT_NE(gs_conf.participant_qos, nullptr);
    Publisher* publisher_ =
        participant_->create_publisher(*(gs_conf.publisher_qos), nullptr, DDS::AllStatusMask);
    EXPECT_NE(publisher_, nullptr);
    EXPECT_NE(gs_conf.subscriber_qos, nullptr);
    Subscriber* subscriber_ =
        participant_->create_subscriber(*(gs_conf.subscriber_qos), nullptr, DDS::AllStatusMask);
    EXPECT_NE(subscriber_, nullptr);

    EXPECT_NE(gs_conf.writer_qos, nullptr);
    EXPECT_EQ(gs_conf.writer_qos->resource_limits.max_samples, 50);
    EXPECT_EQ(gs_conf.writer_qos->resource_limits.max_instances, 1);
    EXPECT_EQ(gs_conf.writer_qos->resource_limits.max_samples_per_instance, 50);
    EXPECT_EQ(gs_conf.writer_qos->history.depth, 1);
    EXPECT_EQ(gs_conf.writer_qos->history.kind, KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(gs_conf.writer_qos->durability.kind, VOLATILE_DURABILITY_QOS);

    EXPECT_EQ(gs_conf.writer_qos->attributes.commKind, 1);
    EXPECT_EQ(gs_conf.writer_qos->attributes.heartbeatPeriod, 4);
    EXPECT_EQ(gs_conf.writer_qos->attributes.nackResponseDelay, 1);
    EXPECT_EQ(gs_conf.writer_qos->attributes.nackSupperRessionDuration, 1);
    EXPECT_EQ(gs_conf.writer_qos->attributes.historyCacheCapacity, 100);
    EXPECT_EQ(gs_conf.writer_qos->attributes.maxFragSize, 65500);
    EXPECT_EQ(gs_conf.writer_qos->attributes.zeroCopyMemorySize, 104857600);
    EXPECT_EQ(gs_conf.writer_qos->attributes.hbWithDataPerSeqNum, 10);
    EXPECT_EQ(gs_conf.writer_qos->attributes.batchSize, 10);

    EXPECT_NE(gs_conf.reader_qos, nullptr);
    EXPECT_EQ(gs_conf.reader_qos->durability.kind, VOLATILE_DURABILITY_QOS);
    EXPECT_EQ(gs_conf.reader_qos->history.depth, 1);
    EXPECT_EQ(gs_conf.reader_qos->resource_limits.max_samples, 50);
    EXPECT_EQ(gs_conf.reader_qos->resource_limits.max_instances, 1);
    EXPECT_EQ(gs_conf.reader_qos->resource_limits.max_samples_per_instance, 50);
    EXPECT_EQ(gs_conf.reader_qos->reliability.kind, RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(gs_conf.reader_qos->ownership.kind, SHARED_OWNERSHIP_QOS);
    EXPECT_EQ(gs_conf.reader_qos->liveliness.kind, AUTOMATIC_LIVELINESS_QOS);
    EXPECT_EQ(gs_conf.reader_qos->liveliness.lease_duration.seconds, Duration_t(1000).seconds);
    EXPECT_EQ(gs_conf.reader_qos->liveliness.lease_duration.fraction, Duration_t(1000).fraction);
    EXPECT_EQ(gs_conf.reader_qos->attributes.commKind, 1);
    EXPECT_EQ(gs_conf.reader_qos->attributes.isAutoOp, true);
    EXPECT_EQ(gs_conf.reader_qos->attributes.heartbeatResponseDelay.seconds, Duration_t(1).seconds);
    EXPECT_EQ(gs_conf.reader_qos->attributes.heartbeatResponseDelay.fraction,
              Duration_t(1).fraction);
    EXPECT_EQ(gs_conf.reader_qos->attributes.heartbeatSuppressionDuration.seconds,
              Duration_t(1).seconds);
    EXPECT_EQ(gs_conf.reader_qos->attributes.heartbeatSuppressionDuration.fraction,
              Duration_t(1).fraction);
    EXPECT_EQ(gs_conf.reader_qos->attributes.ackWitchDataPerSeqNum, 10);

    participant_->delete_topic(topic_);
    participant_->delete_publisher(publisher_);
    participant_->delete_subscriber(subscriber_);
    DomainParticipantFactory::get_instance()->delete_participant(participant_);
}
