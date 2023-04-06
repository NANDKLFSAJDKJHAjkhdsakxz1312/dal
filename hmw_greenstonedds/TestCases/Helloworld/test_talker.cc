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

#include <thread>
#include <iostream>
#include <unistd.h>
#include "hmw/init.h"
#include "hmw/hmw.h"
#include "hmw/domain_participant.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw/config_loader.h"
#include "HelloWorldTopicDataType.h"

int main(int argc, char* argv[])
{
    hmw_load_config_from_path("./config.json", nullptr);
    // create participant
    hmw_domain_participant_t* part =
        hmw_create_domain_participant(20, HMW_PARTICIPANT_QOS_DEFAULT, NULL, HMW_ANY_STATUS);

    // create publisher
    hmw_publisher_t* pub = hmw_domain_participant_create_publisher(
        part, HMW_PUBLISHER_QOS_DEFAULT, NULL, HMW_ANY_STATUS);

    // register type
    hmw_type_support_t* ts = hmw_create_type_support(new HelloWorldTopicDataType());
    hmw_type_support_register_type(ts, part, hmw_type_support_get_type_name(ts));

    // create topic
    hmw_topic_t* topic = hmw_domain_participant_create_topic(
        part, "HelloWorldTopic", "HelloWorldTopicDataType", HMW_TOPIC_QOS_DEFAULT, nullptr, 0);

    // create data writer
    hmw_datawriter_t* writer = hmw_publisher_create_datawriter(
        pub, topic, HMW_DATAWRITER_QOS_DEFAULT, NULL, HMW_ANY_STATUS);

    int seq = 0;
    HelloWorld msg;

    while (true) {
        msg.index(seq++);
        hmw_datawriter_write(writer, &msg, {0, 0, 0, 0});
        std::cout << "[talker]: send msg, index: " << msg.index() << std::endl;
        sleep(1);
    }

    hmw_publisher_delete_datawriter(pub, writer);
    hmw_domain_participant_delete_topic(part, topic);
    hmw_delete_type_support(ts);
    hmw_domain_participant_delete_publisher(part, pub);
    hmw_delete_domain_participant(part);
}