/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <csignal>
#include <thread>
#include <iostream>
#include <unistd.h>
#include <unordered_map>
#include <typeinfo>
#include <cstdlib>
#include "dal/identifier.h"
#include "dal/domain_participant.h"
#include "dal/topic.h"
#include "dal/publisher.h"
#include "dal/config_loader.h"
#include "my_package/msg/all_type.hpp"

volatile sig_atomic_t g_signal_received = false;

void signal_handler(int signal)
{
    g_signal_received = true;
}

static void reg_sigs()
{
    std::signal(SIGINT, signal_handler);
    std::signal(SIGILL, signal_handler);
    std::signal(SIGABRT, signal_handler);
    std::signal(SIGSEGV, signal_handler);
    std::signal(SIGTERM, signal_handler);
    std::signal(SIGBUS, signal_handler);
}

void on_publication_matched(dal_datawriter_t* writer,
                            dal_publication_matched_status_t* status,
                            void* data)
{
    std::cout << "[talker]: publication matched callback, total_cnt = " << status->total_count
              << ", total_cnt change = " << status->total_count_change
              << ", curr_cnt = " << status->current_count
              << ", curr_cnt_change = " << status->current_count_change
              << ", last_sub_handle = " << status->last_subscription_handle.segment_0_ << " "
              << status->last_subscription_handle.segment_1_ << " "
              << status->last_subscription_handle.segment_2_ << " "
              << status->last_subscription_handle.segment_3_ << std::endl;
}

int main(int argc, char* argv[])
{
#if defined(__x86_64__)
    std::string prefix = "/opt/cyber/usr/bin/dal/TestCases/Helloworld/conf/";
#elif defined(__android_aarch64__)
    std::string prefix = "/vendor/etc/dal/conf/";
#else
    std::string prefix = "/usr/bin/examples/bst-hanhai-dal-demo/HelloWorld/conf/";
#endif
    std::string fastdds_conf_path = prefix + "dal_fastdds_profiles.xml";
    std::string cyclonedds_conf_path = prefix + "dal_cyclonedds_config.xml";
    std::string rtidds_conf_path = prefix + "DAL_RTI_USER_QOS_PROFILES.xml";

    std::unordered_map<std::string, const char*> conf_file_path_map = {
        {DAL_FASTDDS_IDENTIFIER, fastdds_conf_path.c_str()},
        {DAL_CYCLONEDDS_IDENTIFIER, cyclonedds_conf_path.c_str()},
        {DAL_RTICONNEXTDDS_IDENTIFIER, rtidds_conf_path.c_str()}};

    reg_sigs();

    // dmabufheap is only supported in dal_fastdds yet.
    const char* dalImpl = std::getenv("DAL_IMPLEMENTATION");
    if (dalImpl && std::strcmp(dalImpl, "fastdds") != 0) {
        std::cerr << "dmabufheap is only supported in dal_fastdds yet." << std::endl;
        return -1;
    }

    setenv("DAL_TOPIC_TYPE_CONF",
        "/usr/bin/examples/bst-hanhai-dal-demo/HelloWorld/conf/dbh_conf.json", 1);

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
    dal_datawriter_listener_callbacks_t writer_callbacks;
    memset(&writer_callbacks, 0, sizeof(writer_callbacks));
    writer_callbacks.on_publication_matched = on_publication_matched;
    dal_datawriter_listener_t* writer_listener = dal_create_datawriter_listener(writer_callbacks);

    dal_datawriter_t* writer =
        dal_publisher_create_datawriter_with_profile(pub,
                                                     topic,
                                                     DAL_DATAWRITER_QOS_DEFAULT,
                                                     "dal_testcase_datawriter_profile",
                                                     writer_listener,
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

    while (!g_signal_received) {
        if (DAL_RETCODE_OK == dal_datawriter_write(writer, &msg, {0, 0, 0, 0})) {
            std::cout << "[talker]: send msg, i16: " << msg.i16 << ", str: " << msg.str
                      << ", unbound_u8_arr's size: " << msg.unbound_u8_arr.size() << std::endl;
        } else {
            std::cout << "[talker]: send msg failed, i16: " << msg.i16 << std::endl;
        }

        msg.i16 += 1;
        std::this_thread::sleep_for(std::chrono::milliseconds(int(1000 / speed)));
    }

    dal_publisher_delete_datawriter(pub, writer);
    dal_domain_participant_delete_topic(part, topic);
    dal_delete_type_support(ts);
    dal_domain_participant_delete_publisher(part, pub);
    dal_delete_domain_participant(part);
}