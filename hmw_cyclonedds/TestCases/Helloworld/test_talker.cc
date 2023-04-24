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
#include "hmw/qos_policy.h"
#include "hmw/domain_participant.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "HelloWorldData.h"

int main(int argc, char* argv[])
{
    // create participant
    hmw_domain_participant_t* participant =
        hmw_create_domain_participant(20, HMW_PARTICIPANT_QOS_DEFAULT, NULL, HMW_ANY_STATUS);

    // create publisher
    hmw_publisher_t* pub = hmw_domain_participant_create_publisher(
        participant, HMW_PUBLISHER_QOS_DEFAULT, NULL, HMW_ANY_STATUS);

    // register type
    hmw_type_support_t* ts = hmw_create_type_support(const_cast<dds_topic_descriptor_t*>(&HelloWorldData_Msg_desc));
    hmw_type_support_register_type(ts, participant, hmw_type_support_get_type_name(ts));

    // create topic
    const char *type_name = hmw_type_support_get_type_name(ts);
    hmw_topic_t* topic = hmw_domain_participant_create_topic(
        participant, "HelloWorldTopic", type_name, HMW_TOPIC_QOS_DEFAULT, nullptr, 0);

    // create data writer
    hmw_datawriter_qos_t *h_qos = create_default_datawriter_qos();
    // h_qos->durability.kind = HMW_TRANSIENT_LOCAL_DURABILITY_QOS;
    // h_qos->history.kind = HMW_KEEP_LAST_HISTORY_QOS;
    // h_qos->history.depth = 1;
    // h_qos->reliability.kind = HMW_RELIABLE_RELIABILITY_QOS;
    // h_qos->reliability.max_blocking_time = {10, 0};
 
    hmw_datawriter_t* writer = hmw_publisher_create_datawriter(
        pub, topic, h_qos, nullptr, HMW_ANY_STATUS);

    int seq = 0;
    HelloWorldData_Msg msg = {0, NULL};
    while (true) {
        msg.userID++;
        hmw_datawriter_write(writer, &msg, {0, 0, 0, 0});
        std::cout << "[talker]: send msg, index: " << msg.userID << std::endl;
        sleep(1);
    }

    hmw_publisher_delete_datawriter(pub, writer);
    hmw_domain_participant_delete_topic(participant, topic);
    hmw_delete_type_support(ts);
    hmw_domain_participant_delete_publisher(participant, pub);
    hmw_delete_domain_participant(participant);
    if (h_qos) {
        delete_datawriter_qos(h_qos);
    }
}