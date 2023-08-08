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
#include <typeinfo>
#include "dal/identifier.h"
#include "dal/domain_participant.h"
#include "dal/topic.h"
#include "dal/publisher.h"
#include "dal/config_loader.h"
#include "mj_interfaces/msg/mjtype.hpp"

std::unordered_map<std::string, const char*> conf_file_path_map = {
    {DAL_FASTDDS_IDENTIFIER, "/usr/bin/dal/TestCases/Helloworld/conf/fastdds_profiles.xml"},
    {DAL_GREENSTONEDDS_IDENTIFIER,
     "/usr/bin/dal/TestCases/Helloworld/conf/greenstonedds_config.json"},
    {DAL_CYCLONEDDS_IDENTIFIER, "/usr/bin/dal/TestCases/Helloworld/conf/cyclonedds_config.xml"},
    {DAL_RTICONNEXTDDS_IDENTIFIER, "/usr/bin/dal/TestCases/Helloworld/conf/USER_QOS_PROFILES.xml"}};

int main(int argc, char* argv[])
{
    dal_load_config_from_path(conf_file_path_map.at(dal_get_identifier()), nullptr);
    // create participant
    dal_domain_participant_t* part =
        dal_create_domain_participant(20, DAL_PARTICIPANT_QOS_DEFAULT, NULL, 0);

    // create publisher
    dal_publisher_t* pub =
        dal_domain_participant_create_publisher(part, DAL_PUBLISHER_QOS_DEFAULT, NULL, 0);

    // register type
    dal_type_support_t* ts =
        dal_create_type_support((void*)(mj_interfaces::msg::Mjtype::FullyQualifiedName()));
    dal_type_support_register_type(ts, part, dal_type_support_get_type_name(ts));

    // create topic
    dal_topic_t* topic = dal_domain_participant_create_topic(part,
                                                             "HelloWorldTopic",
                                                             dal_type_support_get_type_name(ts),
                                                             DAL_TOPIC_QOS_DEFAULT,
                                                             nullptr,
                                                             0);

    dal_datawriter_qos_t* h_qos = create_default_datawriter_qos();
    h_qos->durability.kind = DAL_TRANSIENT_LOCAL_DURABILITY_QOS;
    h_qos->history.kind = DAL_KEEP_LAST_HISTORY_QOS;
    h_qos->history.depth = 10;
    h_qos->reliability.kind = DAL_RELIABLE_RELIABILITY_QOS;
    h_qos->reliability.max_blocking_time = {10, 0};
    
    // create data writer
    // dal_datawriter_t* writer = dal_publisher_create_datawriter(
    //     pub, topic, DAL_DATAWRITER_QOS_DEFAULT, NULL, DAL_ANY_STATUS);
    dal_datawriter_t* writer =
        dal_publisher_create_datawriter(pub, topic, h_qos, NULL, DAL_ANY_STATUS);

    int data_size = 1024;
    if (argc >= 2) {
        data_size = atof(argv[1]);
    }

    double speed = 1;
    if (argc >= 3) {
        speed = atof(argv[2]);
    }

    mj_interfaces::msg::Mjtype msg;
    msg.str = "mjtype";

    while (true) {
        auto ret = dal_datawriter_write(writer, &msg, {0, 0, 0, 0});
        std::cout << "[talker]: write ret: " << ret << std::endl;
        std::cout << "[talker]: send msg, i8: " << msg.i8 << ", i16: " << msg.i16
                  << ", str:" << msg.str << std::endl;
        msg.i8 += 1;
        msg.i16 += 1;
        std::this_thread::sleep_for(std::chrono::milliseconds(int(1000 / speed)));
    }

    delete_datawriter_qos(h_qos);
    dal_publisher_delete_datawriter(pub, writer);
    dal_domain_participant_delete_topic(part, topic);
    dal_delete_type_support(ts);
    dal_domain_participant_delete_publisher(part, pub);
    dal_delete_domain_participant(part);
}