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
#include <sstream>

#include "hmw/domain_participant.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"
#include "hmw/topic.h"
#include "hmw/guid.h"
#include "hmw/participant_monitor.h"

#include "hmw_fastdds/HelloWorldPubSubTypes.h"

#include <fastdds/dds/topic/TopicDataType.hpp>
#include <fastdds/dds/domain/DomainParticipantListener.hpp>

using namespace eprosima::fastdds::dds;

TEST(domain_participant_create_and_delete, test_domain_participant)
{
    hmw_ret_t ret;
    hmw_domain_participant_listener_callbacks_t callbacks;
    hmw_domain_participant_listener_t* listener =
        hmw_create_domain_participant_listener(callbacks);

    hmw_domain_participant_t* participant = hmw_create_domain_participant(
        20, HMW_PARTICIPANT_QOS_DEFAULT, listener, HMW_ANY_STATUS);
    EXPECT_NE(participant->handle_, nullptr);

    ret = hmw_delete_domain_participant_listener(listener);
    EXPECT_EQ(ret, HMW_RETCODE_PRECONDITION_NOT_MET);
    ret = hmw_delete_domain_participant(participant);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    ret = hmw_delete_domain_participant_listener(listener);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
}

TEST(topic_create_and_delete, test_domain_participant)
{
    hmw_ret_t ret;
    hmw_domain_participant_listener_callbacks_t participant_callbacks;
    hmw_domain_participant_listener_t* participant_listener =
        hmw_create_domain_participant_listener(participant_callbacks);
    hmw_domain_participant_t* participant = hmw_create_domain_participant(
        20, HMW_PARTICIPANT_QOS_DEFAULT, participant_listener, HMW_ANY_STATUS);

    hmw_type_support_t* ts =
        hmw_create_type_support((void*)new HelloWorldPubSubType());
    ret = hmw_type_support_register_type(
        ts, participant, hmw_type_support_get_type_name(ts));
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    hmw_topic_listener_callbacks_t topic_callbacks;
    hmw_topic_listener_t* topic_listener =
        hmw_create_topic_listener(topic_callbacks);
    hmw_topic_t* topic =
        hmw_domain_participant_create_topic(participant,
                                            "HelloWorldTopic",
                                            hmw_type_support_get_type_name(ts),
                                            HMW_TOPIC_QOS_DEFAULT,
                                            topic_listener,
                                            HMW_ANY_STATUS);

    EXPECT_NE(topic->handle_, nullptr);

    ret = hmw_delete_topic_listener(topic_listener);
    EXPECT_EQ(ret, HMW_RETCODE_PRECONDITION_NOT_MET);
    ret = hmw_domain_participant_delete_topic(participant, topic);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    ret = hmw_delete_topic_listener(topic_listener);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    hmw_delete_type_support(ts);

    hmw_delete_domain_participant(participant);
    hmw_delete_domain_participant_listener(participant_listener);
}

void monitor_callback(hmw_participant_monitor_info_t* monitor_info)
{
    int i;
    std::string participant_name(monitor_info->participant_name.str,
                                 0,
                                 monitor_info->participant_name.length);

    switch (monitor_info->status) {
        case HMW_PARTICIPANT_ONLINE:
            std::cout << "[HMW_PARTICIPANT_ONLINE] guid:";
            break;
        case HMW_PARTICIPANT_OFFLINE_NORMALLY:
            std::cout << "[HMW_PARTICIPANT_OFFLINE_NORMALLY] guid:";
            break;
        case HMW_PARTICIPANT_OFFLINE_ABNORMALLY:
            std::cout << "[HMW_PARTICIPANT_OFFLINE_ABNORMALLY] guid: ";
            break;
        default: break;
    }
    for (i = 0; i < GUIDPREFIX_SIZE; i++) {
        std::cout << std::setfill('0') << std::setw(2)
                  << (int)(monitor_info->guid.guidprefix.value[i]);
    }

    std::cout << " participant_name: " << participant_name << std::endl;
}

std::string convertHmwGuidToString(hmw_guid_t* guid)
{
    int i;
    std::stringstream ss;
    for (i = 0; i < GUIDPREFIX_SIZE; i++) {
        ss << std::setfill('0') << std::setw(2)
           << (int)(guid->guidprefix.value[i]);
    }
    for (i = 0; i < ENTITYID_SIZE; i++) {
        ss << std::setfill('0') << std::setw(2)
           << (int)(guid->entity_id.value[i]);
    }
    return ss.str();
}

static hmw_guid_t participant_2_guid = {0};

TEST(participant_monitor, test_domain_participant)
{
    hmw_ret_t ret;
    hmw_guid_t participant_guid = {0};
    hmw_domain_participant_listener_callbacks_t participant_callbacks = {0};
    hmw_domain_participant_listener_t* participant_listener =
        hmw_create_domain_participant_listener(participant_callbacks);
    hmw_domain_participant_listener_set_participant_monitor_callback(
        participant_listener, monitor_callback);

    hmw_domain_participant_t* participant = hmw_create_domain_participant(
        20, HMW_PARTICIPANT_QOS_DEFAULT, participant_listener, HMW_ANY_STATUS);
    participant_guid = hmw_domain_participant_get_guid(participant);

    hmw_domain_participant_t* participant_2 = hmw_create_domain_participant(
        20, HMW_PARTICIPANT_QOS_DEFAULT, nullptr, HMW_ANY_STATUS);

    participant_2_guid = hmw_domain_participant_get_guid(participant_2);

    std::this_thread::sleep_for(std::chrono::seconds(3));

    EXPECT_EQ(hmw_guid_is_on_same_host(&participant_guid, &participant_2_guid),
              1);
    EXPECT_EQ(
        hmw_guid_is_on_same_process(&participant_guid, &participant_2_guid), 1);
    EXPECT_EQ(hmw_guidprefix_is_same(&participant_guid, &participant_2_guid), 0)
        << "guid1: " << convertHmwGuidToString(&participant_guid) << "\n"
        << "guid2: " << convertHmwGuidToString(&participant_2_guid);

    ret = hmw_delete_domain_participant(participant_2);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    ret = hmw_delete_domain_participant(participant);
    EXPECT_EQ(ret, HMW_RETCODE_OK);

    hmw_delete_domain_participant_listener(participant_listener);

}