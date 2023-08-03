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

#include <dlfcn.h>
#include <stdlib.h>
#include <unistd.h>
#include <iostream>
#include "hmw/domain_participant.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"

inline std::string get_plugin_path()
{
    const char* root_dir = getenv("DAL_IMPLEMENTATION");
    std::string path;
    if (root_dir == nullptr || std::string(root_dir).empty()) {
        path = "./libhmw_fastdds.so";
    }
    else {
        path = root_dir;
    }

    if (access(path.c_str(), F_OK) != -1) {
        return path;
    }

    path = "/usr/lib/libhmw_fastdds.so";
    if (access(path.c_str(), F_OK) != -1) {
        return path;
    }

    std::cerr << "ERROR: hmw impl plugin path is invalid." << std::endl;
    exit(1);
}

static struct PluginHandle
{
    void* handle_;
    PluginHandle()
    {
        handle_ = dlopen(get_plugin_path().c_str(), RTLD_NOW);
        if (handle_ == nullptr) {
            std::cerr << "ERROR: Unable to open plugin: " << dlerror() << std::endl;
            exit(1);
        }
    }

    ~PluginHandle()
    {
        dlclose(handle_);
    }
} plugin_handle;

#define COMM_FUNCTION_ARG_0(func, return_type)                                                     \
    return_type func()                                                                             \
    {                                                                                              \
        static void* func_handle = dlsym(plugin_handle.handle_, #func);                            \
        if (func_handle == nullptr) {                                                              \
            std::cerr << "ERROR: Unable to find symbol '" << #func << "': " << dlerror()           \
                      << std::endl;                                                                \
            exit(1);                                                                               \
        }                                                                                          \
        return reinterpret_cast<return_type (*)()>(func_handle)();                                 \
    }

#define COMM_FUNCTION_ARG_1(func, type, return_type)                                               \
    return_type func(type arg)                                                                     \
    {                                                                                              \
        static void* func_handle = dlsym(plugin_handle.handle_, #func);                            \
        if (func_handle == nullptr) {                                                              \
            std::cerr << "ERROR: Unable to find symbol '" << #func << "': " << dlerror()           \
                      << std::endl;                                                                \
            exit(1);                                                                               \
        }                                                                                          \
        return reinterpret_cast<return_type (*)(type)>(func_handle)(arg);                          \
    }

#define COMM_FUNCTION_ARG_2(func, type1, type2, return_type)                                       \
    return_type func(type1 arg1, type2 arg2)                                                       \
    {                                                                                              \
        static void* func_handle = dlsym(plugin_handle.handle_, #func);                            \
        if (func_handle == nullptr) {                                                              \
            std::cerr << "ERROR: Unable to find symbol '" << #func << "': " << dlerror()           \
                      << std::endl;                                                                \
            exit(1);                                                                               \
        }                                                                                          \
        return reinterpret_cast<return_type (*)(type1, type2)>(func_handle)(arg1, arg2);           \
    }

#define COMM_FUNCTION_ARG_3(func, type1, type2, type3, return_type)                                \
    return_type func(type1 arg1, type2 arg2, type3 arg3)                                           \
    {                                                                                              \
        static void* func_handle = dlsym(plugin_handle.handle_, #func);                            \
        if (func_handle == nullptr) {                                                              \
            std::cerr << "ERROR: Unable to find symbol '" << #func << "': " << dlerror()           \
                      << std::endl;                                                                \
            exit(1);                                                                               \
        }                                                                                          \
        return reinterpret_cast<return_type (*)(type1, type2, type3)>(func_handle)(                \
            arg1, arg2, arg3);                                                                     \
    }

#define COMM_FUNCTION_ARG_4(func, type1, type2, type3, type4, return_type)                         \
    return_type func(type1 arg1, type2 arg2, type3 arg3, type4 arg4)                               \
    {                                                                                              \
        static void* func_handle = dlsym(plugin_handle.handle_, #func);                            \
        if (func_handle == nullptr) {                                                              \
            std::cerr << "ERROR: Unable to find symbol '" << #func << "': " << dlerror()           \
                      << std::endl;                                                                \
            exit(1);                                                                               \
        }                                                                                          \
        return reinterpret_cast<return_type (*)(type1, type2, type3, type4)>(func_handle)(         \
            arg1, arg2, arg3, arg4);                                                               \
    }

#define COMM_FUNCTION_ARG_5(func, type1, type2, type3, type4, type5, return_type)                  \
    return_type func(type1 arg1, type2 arg2, type3 arg3, type4 arg4, type5 arg5)                   \
    {                                                                                              \
        static void* func_handle = dlsym(plugin_handle.handle_, #func);                            \
        if (func_handle == nullptr) {                                                              \
            std::cerr << "ERROR: Unable to find symbol '" << #func << "': " << dlerror()           \
                      << std::endl;                                                                \
            exit(1);                                                                               \
        }                                                                                          \
        return reinterpret_cast<return_type (*)(type1, type2, type3, type4, type5)>(func_handle)(  \
            arg1, arg2, arg3, arg4, arg5);                                                         \
    }

#define COMM_FUNCTION_ARG_6(func, type1, type2, type3, type4, type5, type6, return_type)           \
    return_type func(type1 arg1, type2 arg2, type3 arg3, type4 arg4, type5 arg5, type6 arg6)       \
    {                                                                                              \
        static void* func_handle = dlsym(plugin_handle.handle_, #func);                            \
        if (func_handle == nullptr) {                                                              \
            std::cerr << "ERROR: Unable to find symbol '" << #func << "': " << dlerror()           \
                      << std::endl;                                                                \
            exit(1);                                                                               \
        }                                                                                          \
        return reinterpret_cast<return_type (*)(type1, type2, type3, type4, type5, type6)>(        \
            func_handle)(arg1, arg2, arg3, arg4, arg5, arg6);                                      \
    }

#ifdef __cplusplus
extern "C" {
#endif

// for test
COMM_FUNCTION_ARG_0(hmw_1, void)
COMM_FUNCTION_ARG_1(hmw_2, int, int)
COMM_FUNCTION_ARG_1(hmw_3, struct hmw_ds*, void)
COMM_FUNCTION_ARG_2(hmw_4, int, int, void)

// API definition
COMM_FUNCTION_ARG_4(hmw_create_domain_participant,
                    hmw_domain_id,
                    hmw_domain_participant_qos_t*,
                    hmw_domain_participant_listener_t*,
                    hmw_status_mask_t,
                    hmw_domain_participant_t*)

COMM_FUNCTION_ARG_1(hmw_delete_domain_participant, hmw_domain_participant_t*, hmw_ret_t)

COMM_FUNCTION_ARG_6(hmw_domain_participant_create_topic,
                    hmw_domain_participant_t*,
                    const char*,
                    const char*,
                    hmw_topic_qos_t*,
                    hmw_topic_listener_t*,
                    hmw_status_mask_t,
                    hmw_topic_t*)

COMM_FUNCTION_ARG_2(hmw_domain_participant_delete_topic,
                    hmw_domain_participant_t*,
                    hmw_topic_t*,
                    hmw_ret_t)

COMM_FUNCTION_ARG_4(hmw_domain_participant_create_publisher,
                    hmw_domain_participant_t*,
                    hmw_publisher_qos_t*,
                    hmw_publisher_listener_t*,
                    hmw_status_mask_t,
                    hmw_publisher_t*)

COMM_FUNCTION_ARG_2(hmw_domain_participant_delete_publisher,
                    hmw_domain_participant_t*,
                    hmw_publisher_t*,
                    hmw_ret_t)

COMM_FUNCTION_ARG_4(hmw_domain_participant_create_subscriber,
                    hmw_domain_participant_t*,
                    hmw_subscriber_qos_t*,
                    hmw_subscriber_listener_t*,
                    hmw_status_mask_t,
                    hmw_subscriber_t*)

COMM_FUNCTION_ARG_2(hmw_domain_participant_delete_subscriber,
                    hmw_domain_participant_t*,
                    hmw_subscriber_t*,
                    hmw_ret_t)

COMM_FUNCTION_ARG_5(hmw_publisher_create_datawriter,
                    hmw_publisher_t*,
                    hmw_topic_t*,
                    hmw_datawriter_qos_t*,
                    hmw_datawriter_listener_t*,
                    hmw_status_mask_t,
                    hmw_datawriter_t*)

COMM_FUNCTION_ARG_2(hmw_publisher_delete_datawriter, hmw_publisher_t*, hmw_datawriter_t*, hmw_ret_t)

COMM_FUNCTION_ARG_5(hmw_subscriber_create_datareader,
                    hmw_subscriber_t*,
                    hmw_topic_description_t*,
                    hmw_datareader_qos_t*,
                    hmw_datareader_listener_t*,
                    hmw_status_mask_t,
                    hmw_datareader_t*)

COMM_FUNCTION_ARG_2(hmw_subscriber_delete_datareader,
                    hmw_subscriber_t*,
                    hmw_datareader_t*,
                    hmw_ret_t)

COMM_FUNCTION_ARG_3(hmw_domain_participant_listener_set_participant_monitor_callback,
                    hmw_domain_participant_listener_t*,
                    hmw_participant_monitor_callback,
                    void*,
                    void)

COMM_FUNCTION_ARG_1(hmw_create_domain_participant_listener,
                    hmw_domain_participant_listener_callbacks_t,
                    hmw_domain_participant_listener_t*)

COMM_FUNCTION_ARG_1(hmw_delete_domain_participant_listener,
                    hmw_domain_participant_listener_t*,
                    hmw_ret_t)

COMM_FUNCTION_ARG_3(
    hmw_datareader_take_next_sample, hmw_datareader_t*, hmw_data, hmw_sample_info_t*, hmw_ret_t)

COMM_FUNCTION_ARG_1(hmw_create_datareader_listener,
                    hmw_datareader_listener_callbacks_t,
                    hmw_datareader_listener_t*)

COMM_FUNCTION_ARG_1(hmw_delete_datareader_listener, hmw_datareader_listener_t*, hmw_ret_t)

COMM_FUNCTION_ARG_3(hmw_datawriter_write, hmw_datawriter_t*, hmw_data, hmw_instance_handle_t, hmw_ret_t)

COMM_FUNCTION_ARG_1(hmw_create_type_support, void*, hmw_type_support_t*)

COMM_FUNCTION_ARG_0(hmw_get_identifier, const char*)

COMM_FUNCTION_ARG_2(hmw_load_config_from_path, const char*, void*, hmw_ret_t)

COMM_FUNCTION_ARG_3(hmw_type_support_register_type,
                    hmw_type_support_t*,
                    hmw_domain_participant_t*,
                    const char*,
                    hmw_ret_t)

COMM_FUNCTION_ARG_1(hmw_create_datawriter_listener,
                    hmw_datawriter_listener_callbacks_t,
                    hmw_datawriter_listener_t*)

COMM_FUNCTION_ARG_1(hmw_delete_datawriter_listener, hmw_datawriter_listener_t*, hmw_ret_t)

COMM_FUNCTION_ARG_3(
    hmw_datawriter_write_with_params, hmw_datawriter_t*, hmw_data, hmw_write_params_t*, hmw_ret_t)

COMM_FUNCTION_ARG_1(hmw_type_support_get_type_name, hmw_type_support_t*, const char*)
COMM_FUNCTION_ARG_1(hmw_delete_type_support, hmw_type_support_t*, void)
COMM_FUNCTION_ARG_1(hmw_domain_participant_delete_contained_entities,
                    hmw_domain_participant_t*,
                    hmw_ret_t)

#ifdef __cplusplus
}
#endif