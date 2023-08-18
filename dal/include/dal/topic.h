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

#ifndef _DAL_TOPIC_H_
#define _DAL_TOPIC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "dal/ret_type.h"
#include "dal/base_type.h"
#include "dal/status.h"

#ifndef _DAL_DOMAIN_PARTICIPANT_H_
typedef struct dal_domain_participant_s dal_domain_participant_t;
#endif

// TYPE SUPPORT
typedef struct dal_type_support_s
{
    void* handle_;
    char* type_name_;
    const void* type_support_impl_;
} dal_type_support_t;

dal_ret_t dal_type_support_register_type(dal_type_support_t* ts,
                                         dal_domain_participant_t* participant,
                                         const char* type_name);

dal_type_support_t* dal_create_type_support(void* type);
dal_ret_t dal_delete_type_support(dal_type_support_t* ts);
const char* dal_type_support_get_type_name(dal_type_support_t* ts);

// TOPIC
typedef struct dal_topic_s
{
    void* handle_;
    const void* type_support_impl_;
} dal_topic_t;

typedef dal_topic_t dal_topic_description_t;

// User must init callbacks' memory to 0 before using.
typedef struct dal_topic_listener_callbacks_s
{
    void (*on_inconsistent_topic)(dal_topic_t*, dal_inconsistent_topic_status_t*, void*);

    // offer callbacks the ability to access external resources, like binding
    // parameters;
    void* data_;
} dal_topic_listener_callbacks_t;

typedef struct dal_topic_listener_s
{
    void* handle_;
} dal_topic_listener_t;

dal_topic_listener_t* dal_create_topic_listener(dal_topic_listener_callbacks_t callbacks);
dal_ret_t dal_delete_topic_listener(dal_topic_listener_t* listener);

dal_ret_t dal_topic_enable(dal_topic_t* topic);
dal_status_condition dal_topic_get_statuscondition(dal_topic_t* topic);
dal_status_mask_t dal_topic_get_status_changes(dal_topic_t* topic);
dal_instance_handle_t dal_topic_get_instance_handle(dal_topic_t* topic);
dal_ret_t dal_topic_set_qos(dal_topic_t* topic, dal_topic_qos_t qos);
dal_ret_t dal_topic_get_qos(dal_topic_t* topic, dal_topic_qos_t* qos);
dal_ret_t
dal_topic_set_listener(dal_topic_t* topic, dal_topic_listener_t* listener, dal_status_mask_t mask);
dal_topic_listener_t* dal_topic_get_listener(dal_topic_t* topic);
// Access the status
dal_ret_t dal_topic_get_inconsistent_topic_status(dal_topic_t* topic,
                                                  dal_inconsistent_topic_status_t* a_status);

// interface ContentFilteredTopic : TopicDescription
// {
//     string get_filter_expression();
//     dal_ret_t get_expression_parameters(
//         inout StringSeq);
//     dal_ret_t set_expression_parameters(
//         in StringSeq expression_parameters);
//     Topic get_related_topic();
// };
// interface MultiTopic : TopicDescription
// {
//     string get_subscription_expression();
//     dal_ret_t get_expression_parameters(
//         inout StringSeq);
//     dal_ret_t set_expression_parameters(
//         in StringSeq expression_parameters);
// };
// ----------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif  // _DAL_TOPIC_H_
