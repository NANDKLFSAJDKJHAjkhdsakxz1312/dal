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
#include "dal/subscriber.h"
#include "dal/topic.h"
#include "dal/config_loader.h"

#include "my_package/msg/all_type.hpp"
void on_data_available_callback(dal_datareader_t* reader, void* data)
{
    dal_sample_info_t info;
    my_package::msg::AllType msg;

    if (dal_datareader_take_next_sample(reader, &msg, &info) == DAL_RETCODE_OK) {
        if (info.valid_data == 1) {
            std::cout << "[lisener]: recv msg, i16: " << msg.i16 << ", str: " << msg.str
                      << ", unbound_u8_arr's size: " << msg.unbound_u8_arr.size() << std::endl;
        }
    } else {
        std::cout << "[lisener]: recv msg failed" << std::endl;
    }
}

int main(int argc, char* argv[])
{
#if defined (__x86_64__)
    std::string prefix = "/opt/cyber/usr/bin/";
#elif defined (__android_aarch64__)
    std::string prefix = "/vendor/lib64/";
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

    // create subscriber
    dal_subscriber_t* sub = dal_domain_participant_create_subscriber_with_profile(
        part, DAL_SUBSCRIBER_QOS_DEFAULT, "dal_testcase_subscriber_profile", NULL, 0);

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

    dal_datareader_listener_callbacks_t reader_callbacks = { };
    reader_callbacks.on_data_available = &on_data_available_callback;
    dal_datareader_listener_t* reader_listener = dal_create_datareader_listener(reader_callbacks);

    // create data reader
    dal_datareader_t* reader =
        dal_subscriber_create_datareader_with_profile(sub,
                                                      topic,
                                                      DAL_DATAREADER_QOS_DEFAULT,
                                                      "dal_testcase_datareader_profile",
                                                      reader_listener,
                                                      DAL_ANY_STATUS);

    int counter = 90;
    while (counter--) {
        sleep(1);
    }

    dal_subscriber_delete_datareader(sub, reader);
    dal_delete_datareader_listener(reader_listener);
    dal_domain_participant_delete_topic(part, topic);
    dal_delete_type_support(ts);
    dal_domain_participant_delete_subscriber(part, sub);
    dal_delete_domain_participant(part);
}