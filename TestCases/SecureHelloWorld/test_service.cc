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
#include "dal/topic.h"
#include "dal/service.h"
#include "dal/domain_participant.h"
#include "dal/identifier.h"
#include "dal/config_loader.h"
#include "my_package/msg/all_type.hpp"
#include "my_package/msg/all_type_under.hpp"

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

void on_request_callback(const void* user_data)
{
    dal_service_t* service = (dal_service_t*)user_data;
    my_package::msg::AllType request;
    dal_service_info_t header;
    bool taken;

    dal_ret_t ret = dal_service_take_request(service, &header, &request, &taken);
    if (ret != DAL_RETCODE_OK) {
        std::cout << "take request failed" << std::endl;
        return;
    } else {
        std::cout << "request received" << std::endl;
        std::cout << "    request.i8 = " << (int32_t)request.i8 << std::endl;
        std::cout << "    request.i16 = " << request.i16 << std::endl;
        std::cout << "    request.i32 = " << request.i32 << std::endl;
        std::cout << "    request.i64 = " << request.i64 << std::endl;
        std::cout << "    request.u8 = " << (int32_t)request.u8 << std::endl;
        std::cout << "    request.u16 = " << request.u16 << std::endl;
        std::cout << "    request.u32 = " << request.u32 << std::endl;
        std::cout << "    request.u64 = " << request.u64 << std::endl;
        std::cout << "    request.f32 = " << request.f32 << std::endl;
        std::cout << "    request.f64 = " << request.f64 << std::endl;
        std::cout << "    request.str = " << request.str << std::endl;
    }

    if (taken) {
        request.i8 = request.i8 + 1;
        request.i16 = request.i16 + 1;
        request.i32 = request.i32 + 1;
        request.i64 = request.i64 + 1;
        request.u8 = request.u8 + 1;
        request.u16 = request.u16 + 1;
        request.u32 = request.u32 + 1;
        request.u64 = request.u64 + 1;
        request.f32 = request.f32 + 1;
        request.f64 = request.f64 + 1;
        request.str = "response";
        ret = dal_service_send_response(service, &header.request_id, &request);
        if (ret != DAL_RETCODE_OK) {
            std::cout << "send response failed" << std::endl;
        } else {
            std::cout << "send response success." << std::endl;
        }
    }
}

int main(int argc, char* argv[])
{
#if defined(__x86_64__)
    std::string prefix = "/opt/cyber/usr/bin/dal/TestCases/SecureHelloworld/conf/";
#elif defined(__android_aarch64__)
    std::string prefix = "/vendor/etc/dal/conf/";
#else
    std::string prefix = "/usr/bin/autoplt/demos/bst-hanhai-dal-demo/SecureHelloworld/conf/";
#endif
    std::string fastdds_conf_path = prefix + "dal_fastdds_profiles.xml";
    std::string cyclonedds_conf_path = prefix + "dal_cyclonedds_config.xml";
    std::string rtidds_conf_path = prefix + "DAL_RTI_USER_QOS_PROFILES.xml";

    std::unordered_map<std::string, const char*> conf_file_path_map = {
        {DAL_FASTDDS_IDENTIFIER, fastdds_conf_path.c_str()},
        {DAL_CYCLONEDDS_IDENTIFIER, cyclonedds_conf_path.c_str()},
        {DAL_RTICONNEXTDDS_IDENTIFIER, rtidds_conf_path.c_str()}};

    reg_sigs();

    dal_load_config_from_path(conf_file_path_map.at(dal_get_identifier()), nullptr);
    // create participant
    dal_domain_participant_t* part = dal_create_domain_participant_with_profile(
        20, DAL_PARTICIPANT_QOS_DEFAULT, "dal_testcase_participant_profile", NULL, 0);

    // register type
    dal_type_support_t* ts =
        dal_create_type_support((void*)(my_package::msg::AllType::FullyQualifiedName()));
    dal_type_support_register_type(ts, part, dal_type_support_get_type_name(ts));

    dal_service_t* service =
        dal_domain_participant_create_service(part,
                                              "HelloWorldService",
                                              dal_type_support_get_type_name(ts),
                                              dal_type_support_get_type_name(ts),
                                              DAL_DATAREADER_QOS_DEFAULT,
                                              DAL_DATAWRITER_QOS_DEFAULT);

    if (!service) {
        std::cout << "create service failed" << std::endl;
        return -1;
    }

    dal_service_set_on_request_callback(service, on_request_callback, service);

    while (!g_signal_received) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        std::cout << "service running..." << std::endl;
    }

    dal_delete_type_support(ts);
    dal_domain_participant_delete_service(part, service);
    dal_delete_domain_participant(part);
}