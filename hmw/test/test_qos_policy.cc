/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include <gtest/gtest.h>

#include "hmw/qos_policy.h"

TEST(test_hmw_qos_policy, hmw_create_and_delete_default_qos_policy) {
    hmw_domain_participant_qos_t * participant_qos = create_default_participant_qos();
    EXPECT_NE(participant_qos, nullptr);
    delete_participant_qos(participant_qos);
    EXPECT_EQ(participant_qos, nullptr);

    hmw_topic_qos_t * topic_qos = create_default_topic_qos();
    EXPECT_NE(topic_qos, nullptr);
    delete_topic_qos(topic_qos);
    EXPECT_EQ(topic_qos, nullptr);

    hmw_publisher_qos_t * publisher_qos = create_default_publisher_qos();
    EXPECT_NE(publisher_qos, nullptr);
    delete_publisher_qos(publisher_qos);
    EXPECT_EQ(publisher_qos, nullptr);

    hmw_subscriber_qos_t * subscriber_qos = create_default_subscriber_qos();
    EXPECT_NE(subscriber_qos, nullptr);
    delete_subscriber_qos(subscriber_qos);
    EXPECT_EQ(subscriber_qos, nullptr);

    hmw_datawriter_qos_t * datawriter_qos = create_default_datawriter_qos();
    EXPECT_NE(datawriter_qos, nullptr);
    delete_datawriter_qos(datawriter_qos);
    EXPECT_EQ(datawriter_qos, nullptr);

    hmw_datareader_qos_t * datareader_qos = create_default_datareader_qos();
    EXPECT_NE(datareader_qos, nullptr);
    delete_datareader_qos(datareader_qos);
    EXPECT_EQ(datareader_qos, nullptr);
}