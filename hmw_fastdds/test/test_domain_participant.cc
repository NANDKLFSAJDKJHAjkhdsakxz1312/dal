/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include <gtest/gtest.h>

#include "hmw/domain_participant.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"
#include "hmw/topic.h"

#include "hmw_fastdds/HelloWorldPubSubTypes.h"

#include <fastdds/dds/topic/TopicDataType.hpp>

using namespace eprosima::fastdds::dds;

TEST(domain_participant_create_and_delete, test_domain_participant) {
    hmw_ret_t ret;
    hmw_domain_participant_listener_callbacks_t callbacks;
    hmw_domain_participant_listener_t * listener =
        hmw_create_domain_participant_listener(&callbacks);

    hmw_domain_participant_t * participant = hmw_create_domain_participant(
        20, HMW_PARTICIPANT_QOS_DEFAULT, listener, HMW_ANY_STATUS);
    EXPECT_NE(participant->handle_, nullptr);

    ret = hmw_delete_domain_participant(participant);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    ret = hmw_delete_domain_participant_listener(listener);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
}

TEST(domain_participant_create_and_delete, test_domain_participant_listener) {
    hmw_ret_t ret;
    hmw_domain_participant_listener_callbacks_t callbacks;
    hmw_domain_participant_listener_t * listener =
        hmw_create_domain_participant_listener(&callbacks);

    hmw_domain_participant_t * participant = hmw_create_domain_participant(
        20, HMW_PARTICIPANT_QOS_DEFAULT, listener, HMW_ANY_STATUS);

    ret = hmw_delete_domain_participant_listener(listener);
    EXPECT_EQ(ret, HMW_RETCODE_PRECONDITION_NOT_MET);
    ret = hmw_delete_domain_participant(participant);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    ret = hmw_delete_domain_participant_listener(listener);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
}

TEST(pub_create_and_delete, test_domain_participant) {
    hmw_ret_t ret;
    hmw_domain_participant_listener_callbacks_t participant_callbacks;
    hmw_domain_participant_listener_t * participant_listener =
        hmw_create_domain_participant_listener(&participant_callbacks);
    hmw_domain_participant_t * participant = hmw_create_domain_participant(
        20, HMW_PARTICIPANT_QOS_DEFAULT, participant_listener, HMW_ANY_STATUS);

    hmw_publisher_listener_callbacks_t pub_callbacks;
    hmw_publisher_listener_t * pub_listener = hmw_create_publisher_listener(&pub_callbacks);
    hmw_publisher_t * pub = hmw_domain_participant_create_publisher(
        participant, HMW_PUBLISHER_QOS_DEFAULT, pub_listener, HMW_ANY_STATUS);
    EXPECT_NE(pub->handle_, nullptr);

    ret = hmw_domain_participant_delete_publisher(participant, pub);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    hmw_delete_publisher_listener(pub_listener);

    hmw_delete_domain_participant(participant);
    hmw_delete_domain_participant_listener(participant_listener);
}

TEST(sub_create_and_delete, test_domain_participant) {
    hmw_ret_t ret;
    hmw_domain_participant_listener_callbacks_t participant_callbacks;
    hmw_domain_participant_listener_t * participant_listener =
        hmw_create_domain_participant_listener(&participant_callbacks);
    hmw_domain_participant_t * participant = hmw_create_domain_participant(
        20, HMW_PARTICIPANT_QOS_DEFAULT, participant_listener, HMW_ANY_STATUS);

    hmw_subscriber_listener_callbacks_t sub_callbacks;
    hmw_subscriber_listener_t * sub_listener = hmw_create_subscriber_listener(&sub_callbacks);
    hmw_subscriber_t * sub = hmw_domain_participant_create_subscriber(
        participant, HMW_SUBSCRIBER_QOS_DEFAULT, sub_listener, HMW_ANY_STATUS);
    EXPECT_NE(sub->handle_, nullptr);

    ret = hmw_domain_participant_delete_subscriber(participant, sub);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    hmw_delete_subscriber_listener(sub_listener);

    hmw_delete_domain_participant(participant);
    hmw_delete_domain_participant_listener(participant_listener);
}

TEST(topic_create_and_delete, test_domain_participant) {
    hmw_ret_t ret;
    hmw_domain_participant_listener_callbacks_t participant_callbacks;
    hmw_domain_participant_listener_t * participant_listener =
        hmw_create_domain_participant_listener(&participant_callbacks);
    hmw_domain_participant_t * participant = hmw_create_domain_participant(
        20, HMW_PARTICIPANT_QOS_DEFAULT, participant_listener, HMW_ANY_STATUS);

    hmw_type_support_t * ts = hmw_create_type_support((void *)new HelloWorldPubSubType());
    ret = hmw_type_support_register_type(ts, participant, hmw_type_support_get_type_name(ts));
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    hmw_topic_listener_callbacks_t topic_callbacks;
    hmw_topic_listener_t * topic_listener = hmw_create_topic_listener(&topic_callbacks);
    hmw_topic_t * topic = hmw_domain_participant_create_topic(
        participant,
        "HelloWorldTopic",
        hmw_type_support_get_type_name(ts),
        HMW_TOPIC_QOS_DEFAULT,
        topic_listener,
        HMW_ANY_STATUS);

    EXPECT_NE(topic->handle_, nullptr);

    ret = hmw_domain_participant_delete_topic(participant, topic);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    hmw_delete_topic_listener(topic_listener);
    hmw_delete_type_support(ts);
    
    hmw_delete_domain_participant(participant);
    hmw_delete_domain_participant_listener(participant_listener);
}