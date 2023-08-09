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
#include "dal/identifier.h"
#include "dal/domain_participant.h"
#include "dal/topic.h"
#include "dal/publisher.h"
#include "dal/subscriber.h"
#include "dal/config_loader.h"
#include "HmwUnderlayMessage.hpp"
#include "HmwVirtualUnderlayMessage.hpp"

std::unordered_map<std::string, const char*> conf_file_path_map = {
    { DAL_FASTDDS_IDENTIFIER, "/usr/bin/dal/TestCases/Helloworld/conf/fastdds_profiles.xml"},
    { DAL_GREENSTONEDDS_IDENTIFIER, "/usr/bin/dal/TestCases/Helloworld/conf/greenstonedds_config.json"},
    { DAL_CYCLONEDDS_IDENTIFIER, "/usr/bin/dal/TestCases/Helloworld/conf/cyclonedds_config.xml"},
    { DAL_RTICONNEXTDDS_IDENTIFIER, "/usr/bin/dal/TestCases/Helloworld/conf/USER_QOS_PROFILES.xml"}
};

void on_data_available_callback(dal_datareader_t* reader, void* data)
{
    (void*)data;
    HmwUnderlayMessage msg;
    dal_sample_info_t info;

    if (dal_datareader_take_next_sample(reader, &msg, &info) == DAL_RETCODE_OK) {
        if (info.valid_data == 1) {
            std::cout << "[lisener]: recv msg, index: " << msg.seq()
                      << ", data_size: " << msg.get_data_length() << std::endl;
        }
    } else {
        std::cout << "[lisener]: recv msg failed" << std::endl;
    }
}

int talker(dal_domain_participant_t* part, dal_topic_t* topic)
{
    // dal_load_config_from_path(conf_file_path_map.at(dal_get_identifier()), nullptr);
    // create participant
    // dal_domain_participant_t* part =
    //     dal_create_domain_participant(20, DAL_PARTICIPANT_QOS_DEFAULT, NULL, 0);

    // create publisher
    dal_publisher_t* pub = dal_domain_participant_create_publisher(
        part, DAL_PUBLISHER_QOS_DEFAULT, NULL, 0);

    // register type
    // HmwUnderlayMessage::Enable();
    // dal_type_support_t* ts = dal_create_type_support(HmwUnderlayMessage::GetTypeSupport());
    // dal_type_support_register_type(ts, part, dal_type_support_get_type_name(ts));

    // // create topic
    // dal_topic_t* topic = dal_domain_participant_create_topic(part,
    //                                                          "HelloWorldTopic",
    //                                                          dal_type_support_get_type_name(ts),
    //                                                          DAL_TOPIC_QOS_DEFAULT,
    //                                                          nullptr,
    //                                                          0);

    dal_datawriter_qos_t *d_qos = create_default_datawriter_qos();
    // d_qos->durability.kind = DAL_TRANSIENT_LOCAL_DURABILITY_QOS;
    // d_qos->history.kind = DAL_KEEP_LAST_HISTORY_QOS;
    // d_qos->history.depth = 10;
    // d_qos->reliability.kind = DAL_RELIABLE_RELIABILITY_QOS;
    // d_qos->reliability.max_blocking_time = {10, 0};
    // create data writer
    // dal_datawriter_t* writer = dal_publisher_create_datawriter(
    //     pub, topic, DAL_DATAWRITER_QOS_DEFAULT, NULL, DAL_ANY_STATUS);
    dal_datawriter_t* writer = dal_publisher_create_datawriter(
        pub, topic, d_qos, NULL, DAL_ANY_STATUS);

    int data_size = 10;
    double speed = 1;
    int seq = 0;
    HmwUnderlayMessage msg;
    msg.set_data_length(data_size);
    uint8_t* ptr = msg.get_data_ptr();
    memset(ptr, 'S', data_size);

    while (true) {
        msg.seq(seq++);
        dal_datawriter_write(writer, &msg, {0, 0, 0, 0});
        std::cout << "[talker]: send msg, index: " << msg.seq()
                  << ", data_size: " << msg.get_data_length() << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(int(1000 / speed)));
    }

    // delete_datawriter_qos(d_qos);
    // dal_publisher_delete_datawriter(pub, writer);
    // dal_domain_participant_delete_topic(part, topic);
    // dal_delete_type_support(ts);
    // HmwUnderlayMessage::Disable();
    // dal_domain_participant_delete_publisher(part, pub);
    // dal_delete_domain_participant(part);
}

int listener(dal_domain_participant_t* part, dal_topic_t* topic)
{
    // dal_load_config_from_path(conf_file_path_map.at(dal_get_identifier()), nullptr);
    // create participant
    // dal_domain_participant_t* part =
    //     dal_create_domain_participant(20, DAL_PARTICIPANT_QOS_DEFAULT, NULL, 0);

    // create subscriber
    dal_subscriber_t* sub = dal_domain_participant_create_subscriber(
        part, DAL_SUBSCRIBER_QOS_DEFAULT, NULL, 0);

    // register type
    // HmwUnderlayMessage::Enable();
    // dal_type_support_t* ts = dal_create_type_support(HmwUnderlayMessage::GetTypeSupport());
    // dal_type_support_register_type(ts, part, dal_type_support_get_type_name(ts));

    // // create topic
    // dal_topic_t* topic = dal_domain_participant_create_topic(part,
    //                                                          "HelloWorldTopic",
    //                                                          dal_type_support_get_type_name(ts),
    //                                                          DAL_TOPIC_QOS_DEFAULT,
    //                                                          nullptr,
    //                                                          0);

    // create data reader
    dal_datareader_listener_callbacks_t reader_callbacks = {0};
    reader_callbacks.on_data_available = &on_data_available_callback;
    dal_datareader_listener_t* reader_listener = dal_create_datareader_listener(reader_callbacks);
    dal_datareader_qos_t *d_qos = create_default_datareader_qos();
    // d_qos->durability.kind = DAL_TRANSIENT_LOCAL_DURABILITY_QOS;
    // d_qos->history.kind = DAL_KEEP_LAST_HISTORY_QOS;
    // d_qos->history.depth = 10;
    // d_qos->reliability.kind = DAL_RELIABLE_RELIABILITY_QOS;
    // d_qos->reliability.max_blocking_time = {10, 0};
    // dal_datareader_t* reader = dal_subscriber_create_datareader(
    //     sub, topic, DAL_DATAREADER_QOS_DEFAULT, reader_listener, DAL_ANY_STATUS);
    dal_datareader_t* reader = dal_subscriber_create_datareader(
        sub, topic, d_qos, reader_listener, DAL_ANY_STATUS);
    // while (true) {
    //     sleep(1);
    // }
    // delete_datareader_qos(d_qos);
    // dal_subscriber_delete_datareader(sub, reader);
    // dal_delete_datareader_listener(reader_listener);
    // dal_domain_participant_delete_topic(part, topic);
    // dal_delete_type_support(ts);
    // HmwUnderlayMessage::Disable();
    // dal_domain_participant_delete_subscriber(part, sub);
    // dal_delete_domain_participant(part);
}

int main(int argc, char *argv[])
{
    dal_domain_participant_t* part =
        dal_create_domain_participant(20, DAL_PARTICIPANT_QOS_DEFAULT, NULL, 0);
    HmwUnderlayMessage::Enable();
    dal_type_support_t* ts = dal_create_type_support(HmwUnderlayMessage::GetTypeSupport());
    dal_type_support_register_type(ts, part, dal_type_support_get_type_name(ts));

    // create topic
    dal_topic_t* topic = dal_domain_participant_create_topic(part,
                                                             "HelloWorldTopic",
                                                             dal_type_support_get_type_name(ts),
                                                             DAL_TOPIC_QOS_DEFAULT,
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