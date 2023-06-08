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
#include <unordered_map>
#include "hmw/identifier.h"
#include "hmw/domain_participant.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"
#include "hmw/config_loader.h"
#include "HmwUnderlayMessage.hpp"
#include "HmwVirtualUnderlayMessage.hpp"

std::unordered_map<std::string, const char*> conf_file_path_map = {
    { HMW_FASTDDS_IDENTIFIER, "/usr/bin/hmw/TestCases/Helloworld/conf/fastdds_profiles.xml"},
    { HMW_GREENSTONEDDS_IDENTIFIER, "/usr/bin/hmw/TestCases/Helloworld/conf/greenstonedds_config.json"},
    { HMW_CYCLONEDDS_IDENTIFIER, "/usr/bin/hmw/TestCases/Helloworld/conf/cyclonedds_config.xml"},
    { HMW_RTICONNEXTDDS_IDENTIFIER, "/usr/bin/hmw/TestCases/Helloworld/conf/USER_QOS_PROFILES.xml"}
};

void on_data_available_callback(hmw_datareader_t* reader, void* data)
{
    (void*)data;
    HmwUnderlayMessage msg;
    hmw_sample_info_t info;

    if (hmw_datareader_take_next_sample(reader, &msg, &info) == HMW_RETCODE_OK) {
        if (info.valid_data == 1) {
            std::cout << "[lisener]: recv msg, index: " << msg.seq()
                      << ", data_size: " << msg.get_data_length() << std::endl;
        }
    } else {
        std::cout << "[lisener]: recv msg failed" << std::endl;
    }
}

int talker(hmw_domain_participant_t* part, hmw_topic_t* topic)
{
    // hmw_load_config_from_path(conf_file_path_map.at(hmw_get_identifier()), nullptr);
    // create participant
    // hmw_domain_participant_t* part =
    //     hmw_create_domain_participant(20, HMW_PARTICIPANT_QOS_DEFAULT, NULL, 0);

    // create publisher
    hmw_publisher_t* pub = hmw_domain_participant_create_publisher(
        part, HMW_PUBLISHER_QOS_DEFAULT, NULL, 0);

    // register type
    // HmwUnderlayMessage::Enable();
    // hmw_type_support_t* ts = hmw_create_type_support(HmwUnderlayMessage::GetTypeSupport());
    // hmw_type_support_register_type(ts, part, hmw_type_support_get_type_name(ts));

    // // create topic
    // hmw_topic_t* topic = hmw_domain_participant_create_topic(part,
    //                                                          "HelloWorldTopic",
    //                                                          hmw_type_support_get_type_name(ts),
    //                                                          HMW_TOPIC_QOS_DEFAULT,
    //                                                          nullptr,
    //                                                          0);

    hmw_datawriter_qos_t *h_qos = create_default_datawriter_qos();
    // h_qos->durability.kind = HMW_TRANSIENT_LOCAL_DURABILITY_QOS;
    // h_qos->history.kind = HMW_KEEP_LAST_HISTORY_QOS;
    // h_qos->history.depth = 10;
    // h_qos->reliability.kind = HMW_RELIABLE_RELIABILITY_QOS;
    // h_qos->reliability.max_blocking_time = {10, 0};
    // create data writer
    // hmw_datawriter_t* writer = hmw_publisher_create_datawriter(
    //     pub, topic, HMW_DATAWRITER_QOS_DEFAULT, NULL, HMW_ANY_STATUS);
    hmw_datawriter_t* writer = hmw_publisher_create_datawriter(
        pub, topic, h_qos, NULL, HMW_ANY_STATUS);

    int data_size = 10;
    double speed = 1;
    int seq = 0;
    HmwUnderlayMessage msg;
    msg.set_data_length(data_size);
    uint8_t* ptr = msg.get_data_ptr();
    memset(ptr, 'S', data_size);

    while (true) {
        msg.seq(seq++);
        hmw_datawriter_write(writer, &msg, {0, 0, 0, 0});
        std::cout << "[talker]: send msg, index: " << msg.seq()
                  << ", data_size: " << msg.get_data_length() << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(int(1000 / speed)));
    }

    // delete_datawriter_qos(h_qos);
    // hmw_publisher_delete_datawriter(pub, writer);
    // hmw_domain_participant_delete_topic(part, topic);
    // hmw_delete_type_support(ts);
    // HmwUnderlayMessage::Disable();
    // hmw_domain_participant_delete_publisher(part, pub);
    // hmw_delete_domain_participant(part);
}

int listener(hmw_domain_participant_t* part, hmw_topic_t* topic)
{
    // hmw_load_config_from_path(conf_file_path_map.at(hmw_get_identifier()), nullptr);
    // create participant
    // hmw_domain_participant_t* part =
    //     hmw_create_domain_participant(20, HMW_PARTICIPANT_QOS_DEFAULT, NULL, 0);

    // create subscriber
    hmw_subscriber_t* sub = hmw_domain_participant_create_subscriber(
        part, HMW_SUBSCRIBER_QOS_DEFAULT, NULL, 0);

    // register type
    // HmwUnderlayMessage::Enable();
    // hmw_type_support_t* ts = hmw_create_type_support(HmwUnderlayMessage::GetTypeSupport());
    // hmw_type_support_register_type(ts, part, hmw_type_support_get_type_name(ts));

    // // create topic
    // hmw_topic_t* topic = hmw_domain_participant_create_topic(part,
    //                                                          "HelloWorldTopic",
    //                                                          hmw_type_support_get_type_name(ts),
    //                                                          HMW_TOPIC_QOS_DEFAULT,
    //                                                          nullptr,
    //                                                          0);

    // create data reader
    hmw_datareader_listener_callbacks_t reader_callbacks = {0};
    reader_callbacks.on_data_available = &on_data_available_callback;
    hmw_datareader_listener_t* reader_listener = hmw_create_datareader_listener(reader_callbacks);
    hmw_datareader_qos_t *h_qos = create_default_datareader_qos();
    // h_qos->durability.kind = HMW_TRANSIENT_LOCAL_DURABILITY_QOS;
    // h_qos->history.kind = HMW_KEEP_LAST_HISTORY_QOS;
    // h_qos->history.depth = 10;
    // h_qos->reliability.kind = HMW_RELIABLE_RELIABILITY_QOS;
    // h_qos->reliability.max_blocking_time = {10, 0};
    // hmw_datareader_t* reader = hmw_subscriber_create_datareader(
    //     sub, topic, HMW_DATAREADER_QOS_DEFAULT, reader_listener, HMW_ANY_STATUS);
    hmw_datareader_t* reader = hmw_subscriber_create_datareader(
        sub, topic, h_qos, reader_listener, HMW_ANY_STATUS);
    // while (true) {
    //     sleep(1);
    // }
    // delete_datareader_qos(h_qos);
    // hmw_subscriber_delete_datareader(sub, reader);
    // hmw_delete_datareader_listener(reader_listener);
    // hmw_domain_participant_delete_topic(part, topic);
    // hmw_delete_type_support(ts);
    // HmwUnderlayMessage::Disable();
    // hmw_domain_participant_delete_subscriber(part, sub);
    // hmw_delete_domain_participant(part);
}

int main(int argc, char *argv[])
{
    hmw_domain_participant_t* part =
        hmw_create_domain_participant(20, HMW_PARTICIPANT_QOS_DEFAULT, NULL, 0);
    HmwUnderlayMessage::Enable();
    hmw_type_support_t* ts = hmw_create_type_support(HmwUnderlayMessage::GetTypeSupport());
    hmw_type_support_register_type(ts, part, hmw_type_support_get_type_name(ts));

    // create topic
    hmw_topic_t* topic = hmw_domain_participant_create_topic(part,
                                                             "HelloWorldTopic",
                                                             hmw_type_support_get_type_name(ts),
                                                             HMW_TOPIC_QOS_DEFAULT,
                                                             nullptr,
                                                             0);
    listener(part, topic);
    talker(part, topic);
    // std::thread talk = std::thread(talker, part);
    // std::thread listen = std::thread(listener, part);
    // if (talk.joinable()) talk.join();
    // if (listen.joinable()) listen.join();
    return 0;
}