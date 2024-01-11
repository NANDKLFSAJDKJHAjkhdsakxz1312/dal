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
#include "my_package/msg/all_type.hpp"

int main(int argc, char* argv[])
{
#if defined (__x86_64__)
    std::string prefix = "/opt/cyber/usr/bin/";
#elif defined (__android_aarch64__)
    std::string prefix = "/system/lib64/";
#else
    std::string prefix = "/usr/bin/";
#endif
    std::string fastdds_conf_path = prefix + "dal/TestCases/Helloworld/conf/dal_fastdds_profiles.xml";
    std::string gsdds_conf_path = prefix + "dal/TestCases/Helloworld/conf/greenstonedds_config.json";
    std::string cyclonedds_conf_path = prefix + "dal/TestCases/Helloworld/conf/dal_cyclonedds_config.xml";
    std::string rtidds_conf_path = prefix + "dal/TestCases/Helloworld/conf/DAL_RTI_USER_QOS_PROFILES.xml";

    std::unordered_map<std::string, const char*> conf_file_path_map = {
        {DAL_FASTDDS_IDENTIFIER, fastdds_conf_path.c_str()},
        {DAL_GREENSTONEDDS_IDENTIFIER, gsdds_conf_path.c_str()},
        {DAL_CYCLONEDDS_IDENTIFIER, cyclonedds_conf_path.c_str()},
        {DAL_RTICONNEXTDDS_IDENTIFIER, rtidds_conf_path.c_str()}
    };

    dal_load_config_from_path(conf_file_path_map.at(dal_get_identifier()), nullptr);
    // create participant
    dal_domain_participant_t* part = dal_create_domain_participant_with_profile(
        20, DAL_PARTICIPANT_QOS_DEFAULT, "dal_testcase_participant_profile", NULL, 0);

    // create publisher
    dal_publisher_t* pub = dal_domain_participant_create_publisher_with_profile(
        part, DAL_PUBLISHER_QOS_DEFAULT, "dal_testcase_publisher_profile", NULL, 0);

    // register type
    dal_type_support_t* ts =
        dal_create_type_support((void*)(my_package::msg::AllType::FullyQualifiedName()));
    dal_type_support_register_type(ts, part, dal_type_support_get_type_name(ts));

    // create topic
    dal_topic_t* topic =
        dal_domain_participant_create_topic_with_profile(part,
                                                         "HelloWorldTopic",
                                                         dal_type_support_get_type_name(ts),
                                                         DAL_TOPIC_QOS_DEFAULT,
                                                         "dal_testcase_topic_profile",
                                                         nullptr,
                                                         0);

    // create data writer
    dal_datawriter_t* writer =
        dal_publisher_create_datawriter_with_profile(pub,
                                                     topic,
                                                     DAL_DATAWRITER_QOS_DEFAULT,
                                                     "dal_testcase_datawriter_profile",
                                                     NULL,
                                                     DAL_ANY_STATUS);

    int data_size = 1024;
    if (argc >= 2) {
        data_size = atof(argv[1]);
    }

    double speed = 1;
    if (argc >= 3) {
        speed = atof(argv[2]);
    }

    my_package::msg::AllType msg;
    msg.str = "AllType";
    msg.unbound_u8_arr = std::vector<uint8_t>(data_size, 8);
    msg.under.name = "AllTypeUnder";
    msg.under.un_int_arr = std::vector<int32_t>(1, 8);

    int counter = 90;
    while (counter--) {
        auto ret = dal_datawriter_write(writer, &msg, {0, 0, 0, 0});
        std::cout << "[talker]: send msg, i16: " << msg.i16 << ", str:" << msg.str
                  << ", unbound_u8_arr's size: " << msg.unbound_u8_arr.size() << std::endl;
        msg.i16 += 1;
        std::this_thread::sleep_for(std::chrono::milliseconds(int(1000 / speed)));
    }

    dal_publisher_delete_datawriter(pub, writer);
    dal_domain_participant_delete_topic(part, topic);
    dal_delete_type_support(ts);
    dal_domain_participant_delete_publisher(part, pub);
    dal_delete_domain_participant(part);
}