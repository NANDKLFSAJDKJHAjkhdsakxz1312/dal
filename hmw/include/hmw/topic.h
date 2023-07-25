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

#ifndef _HMW_TOPIC_H_
#define _HMW_TOPIC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "hmw/ret_type.h"
#include "hmw/base_type.h"
#include "hmw/status.h"

#ifndef _HMW_DOMAIN_PARTICIPANT_H_
typedef struct hmw_domain_participant_s hmw_domain_participant_t;
#endif

// TYPE SUPPORT
typedef struct hmw_type_support_s
{
    void* handle_;
    char* type_name_;
    const void* type_support_impl_;
} hmw_type_support_t;

hmw_ret_t hmw_type_support_register_type(hmw_type_support_t* ts,
                                         hmw_domain_participant_t* participant,
                                         const char* type_name);

hmw_type_support_t* hmw_create_type_support(void* type);
void hmw_delete_type_support(hmw_type_support_t* ts);
const char* hmw_type_support_get_type_name(hmw_type_support_t* ts);

// TOPIC
typedef struct hmw_topic_s
{
    void* handle_;
    const void* type_support_impl_;
} hmw_topic_t;

typedef hmw_topic_t hmw_topic_description_t;

// User must init callbacks' memory to 0 before using.
typedef struct hmw_topic_listener_callbacks_s
{
    void (*on_inconsistent_topic)(hmw_topic_t*, hmw_inconsistent_topic_status_t*, void*);

    // offer callbacks the ability to access external resources, like binding
    // parameters;
    void* data_;
} hmw_topic_listener_callbacks_t;

typedef struct hmw_topic_listener_s
{
    void* handle_;
} hmw_topic_listener_t;

hmw_topic_listener_t* hmw_create_topic_listener(hmw_topic_listener_callbacks_t callbacks);
hmw_ret_t hmw_delete_topic_listener(hmw_topic_listener_t* listener);

hmw_ret_t hmw_topic_enable(hmw_topic_t* topic);
hmw_status_condition hmw_topic_get_statuscondition(hmw_topic_t* topic);
hmw_status_mask_t hmw_topic_get_status_changes(hmw_topic_t* topic);
hmw_instance_handle_t hmw_topic_get_instance_handle(hmw_topic_t* topic);
hmw_ret_t hmw_topic_set_qos(hmw_topic_t* topic, hmw_topic_qos_t qos);
hmw_ret_t hmw_topic_get_qos(hmw_topic_t* topic, hmw_topic_qos_t* qos);
hmw_ret_t
hmw_topic_set_listener(hmw_topic_t* topic, hmw_topic_listener_t* listener, hmw_status_mask_t mask);
hmw_topic_listener_t* hmw_topic_get_listener(hmw_topic_t* topic);
// Access the status
hmw_ret_t hmw_topic_get_inconsistent_topic_status(hmw_topic_t* topic,
                                                  hmw_inconsistent_topic_status_t* a_status);

// interface ContentFilteredTopic : TopicDescription
// {
//     string get_filter_expression();
//     hmw_ret_t get_expression_parameters(
//         inout StringSeq);
//     hmw_ret_t set_expression_parameters(
//         in StringSeq expression_parameters);
//     Topic get_related_topic();
// };
// interface MultiTopic : TopicDescription
// {
//     string get_subscription_expression();
//     hmw_ret_t get_expression_parameters(
//         inout StringSeq);
//     hmw_ret_t set_expression_parameters(
//         in StringSeq expression_parameters);
// };
// ----------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif  // _HMW_TOPIC_H_
