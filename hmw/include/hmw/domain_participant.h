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

#ifndef _HMW_DOMAIN_PARTICIPANT_H_
#define _HMW_DOMAIN_PARTICIPANT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "hmw/base_type.h"
#include "hmw/ret_type.h"
#include "hmw/status.h"
#include "hmw/instance_handle.h"
#include "hmw/string_sequence.h"
#include "hmw/participant_monitor.h"

#ifndef _HMW_BASE_TYPE_
typedef struct hmw_time_s hmw_time_t;
typedef struct hmw_duration_s hmw_duration_t;
#endif

#ifndef _HMW_TOPIC_H_
typedef struct hmw_topic_s hmw_topic_t;
typedef struct hmw_topic_listener_s hmw_topic_listener_t;
typedef hmw_topic_t hmw_topic_description_t;
#endif

#ifndef _HMW_PUBLISHER_H_
typedef struct hmw_datawriter_s hmw_datawriter_t;
typedef struct hmw_publisher_s hmw_publisher_t;
typedef struct hmw_publisher_listener_s hmw_publisher_listener_t;
#endif

#ifndef _HMW_SUBSCRIBER_H_
typedef struct hmw_subscriber_s hmw_subscriber_t;
typedef struct hmw_datareader_s hmw_datareader_t;
typedef struct hmw_subscriber_listener_s hmw_subscriber_listener_t;
#endif

#ifndef _HMW_CONDITION_H_
typedef struct hmw_status_condition_s hmw_status_condition_t;
#endif

typedef struct hmw_domain_participant_s
{
    void* handle_;
} hmw_domain_participant_t;

// User must init callbacks' memory to 0 before using.
typedef struct hmw_domain_participant_listener_callbacks_s
{
    void (*on_inconsistent_topic)(hmw_topic_t*, hmw_inconsistent_topic_status_t*, void*);
    void (*on_liveliness_lost)(hmw_datawriter_t*, hmw_liveliness_lost_status_t*, void*);
    void (*on_offered_deadline_missed)(hmw_datawriter_t*,
                                       hmw_offered_deadline_missed_status_t*,
                                       void*);
    void (*on_offered_incompatible_qos)(hmw_datawriter_t*,
                                        hmw_offered_incompatible_qos_status_t*,
                                        void*);
    void (*on_data_on_readers)(hmw_subscriber_t*, void*);
    void (*on_sample_lost)(hmw_datareader_t*, hmw_sample_lost_status_t*, void*);
    void (*on_data_available)(hmw_datareader_t*, void*);
    void (*on_sample_rejected)(hmw_datareader_t*, hmw_sample_rejected_status_t*, void*);
    void (*on_liveliness_changed)(hmw_datareader_t*, hmw_liveliness_changed_status_t*, void*);
    void (*on_requested_deadline_missed)(hmw_datareader_t*,
                                         hmw_requested_deadline_missed_status_t*,
                                         void*);
    void (*on_requested_incompatible_qos)(hmw_datareader_t*,
                                          hmw_requested_incompatible_qos_status_t*,
                                          void*);
    void (*on_publication_matched)(hmw_datawriter_t*, hmw_publication_matched_status_t*, void*);
    void (*on_subscription_matched)(hmw_datareader_t*, hmw_subscription_matched_status_t*, void*);

    // offer callbacks the ability to access external resources, like binding
    // parameters;
    void* data_;
} hmw_domain_participant_listener_callbacks_t;

typedef struct hmw_domain_participant_listener_s
{
    void* handle_;
} hmw_domain_participant_listener_t;

hmw_domain_participant_listener_t*
hmw_create_domain_participant_listener(hmw_domain_participant_listener_callbacks_t callbacks);
hmw_ret_t hmw_delete_domain_participant_listener(hmw_domain_participant_listener_t* listener);

hmw_ret_t hmw_domain_participant_enable(hmw_domain_participant_t* entity);

hmw_status_condition_t*
hmw_domain_participant_get_statuscondition(hmw_domain_participant_t* entity);

hmw_status_mask_t hmw_domain_participant_get_status_changes(hmw_domain_participant_t* entity);

hmw_instance_handle_t hmw_domain_participant_get_instance_handle(hmw_domain_participant_t* entity);

hmw_publisher_t* hmw_domain_participant_create_publisher(hmw_domain_participant_t* participant,
                                                         hmw_publisher_qos_t* qos,
                                                         hmw_publisher_listener_t* listener,
                                                         hmw_status_mask_t mask);

hmw_ret_t hmw_domain_participant_delete_publisher(hmw_domain_participant_t* participant,
                                                  hmw_publisher_t* pub);

hmw_subscriber_t* hmw_domain_participant_create_subscriber(hmw_domain_participant_t* participant,
                                                           hmw_subscriber_qos_t* qos,
                                                           hmw_subscriber_listener_t* sub_listener,
                                                           hmw_status_mask_t mask);

hmw_ret_t hmw_domain_participant_delete_subscriber(hmw_domain_participant_t* participant,
                                                   hmw_subscriber_t* sub);

hmw_subscriber_t* hmw_domain_participant_get_builtin_subscriber(hmw_domain_participant_t* part);

hmw_topic_t* hmw_domain_participant_create_topic(hmw_domain_participant_t* participant,
                                                 const char* topic_name,
                                                 const char* type_name,
                                                 hmw_topic_qos_t* qos,
                                                 hmw_topic_listener_t* listener,
                                                 hmw_status_mask_t mask);

hmw_ret_t hmw_domain_participant_delete_topic(hmw_domain_participant_t* participant,
                                              hmw_topic_t* topic);

hmw_topic_t* hmw_domain_participant_find_topic(hmw_domain_participant_t* participant,
                                               const char* topic_name,
                                               hmw_duration_t* timeout);

hmw_topic_description_t*
hmw_domain_participant_lookup_topicdescription(hmw_domain_participant_t* participant,
                                               const char* name);

hmw_content_filtered_topic
hmw_domain_participant_create_contentfilteredtopic(hmw_domain_participant_t* participant,
                                                   const char* name,
                                                   hmw_topic_t* related_topic,
                                                   const char* filter_expression,
                                                   hmw_stringseq_t* expression_parameters);

hmw_ret_t
hmw_domain_participant_delete_contentfilteredtopic(hmw_domain_participant_t* participant,
                                                   hmw_content_filtered_topic contentfilteredtopic);

hmw_multi_topic hmw_domain_participant_create_multitopic(hmw_domain_participant_t* participant,
                                                    const char* name,
                                                    const char* type_name,
                                                    const char* subscription_expression,
                                                    hmw_stringseq_t* expression_parameters);

hmw_ret_t hmw_domain_participant_delete_multitopic(hmw_domain_participant_t* participant,
                                                   hmw_multi_topic multitopic);

hmw_ret_t hmw_domain_participant_delete_contained_entities(hmw_domain_participant_t* part);

hmw_ret_t hmw_domain_participant_set_qos(hmw_domain_participant_t* participant,
                                         hmw_domain_participant_qos_t* qos);

hmw_ret_t hmw_domain_participant_get_qos(hmw_domain_participant_qos_t* qos);

hmw_ret_t hmw_domain_participant_set_listener(hmw_domain_participant_t* participant,
                                              hmw_domain_participant_listener_t* listener,
                                              hmw_status_mask_t mask);

hmw_domain_participant_listener_t*
hmw_domain_participant_get_listener(hmw_domain_participant_t* part);

hmw_ret_t hmw_domain_participant_ignore_participant(hmw_domain_participant_t* participant,
                                                    hmw_instance_handle_t handle);

hmw_ret_t hmw_domain_participant_ignore_topic(hmw_domain_participant_t* participant,
                                              hmw_instance_handle_t handle);

hmw_ret_t hmw_domain_participant_ignore_publication(hmw_domain_participant_t* participant,
                                                    hmw_instance_handle_t handle);

hmw_ret_t hmw_domain_participant_ignore_subscription(hmw_domain_participant_t* participant,
                                                     hmw_instance_handle_t handle);

hmw_domain_id hmw_domain_participant_get_domain_id(hmw_domain_participant_t* part);

hmw_ret_t hmw_domain_participant_assert_liveliness(hmw_domain_participant_t* part);

hmw_ret_t hmw_domain_participant_set_default_publisher_qos(hmw_domain_participant_t* participant,
                                                           hmw_publisher_qos_t qos);

hmw_ret_t hmw_domain_participant_get_default_publisher_qos(hmw_domain_participant_t* participant,
                                                           hmw_publisher_qos_t* qos);

hmw_ret_t hmw_domain_participant_set_default_subscriber_qos(hmw_domain_participant_t* participant,
                                                            hmw_subscriber_qos_t qos);

hmw_ret_t hmw_domain_participant_get_default_subscriber_qos(hmw_domain_participant_t* participant,
                                                            hmw_subscriber_qos_t* qos);

hmw_ret_t hmw_domain_participant_set_default_topic_qos(hmw_domain_participant_t* participant,
                                                       hmw_topic_qos_t qos);

hmw_ret_t hmw_domain_participant_get_default_topic_qos(hmw_domain_participant_t* participant,
                                                       hmw_topic_qos_t* qos);

hmw_ret_t hmw_domain_participant_get_discovered_participants(hmw_domain_participant_t* participant,
                                                             InstanceHandleSeq participant_handles);

hmw_ret_t
hmw_domain_participant_get_discovered_participant_data(hmw_domain_participant_t* participant,
                                                       ParticipantBuiltinTopicData participant_data,
                                                       hmw_instance_handle_t participant_handle);

hmw_ret_t hmw_domain_participant_get_discovered_topics(hmw_domain_participant_t* participant,
                                                       InstanceHandleSeq topic_handles);

hmw_ret_t hmw_domain_participant_get_discovered_topic_data(hmw_domain_participant_t* participant,
                                                           TopicBuiltinTopicData topic_data,
                                                           hmw_instance_handle_t topic_handle);

BOOLEAN
hmw_domain_participant_contains_entity(hmw_domain_participant_t* participant,
                                       hmw_instance_handle_t a_handle);

hmw_ret_t hmw_domain_participant_get_current_time(hmw_domain_participant_t* participant,
                                                  hmw_time_t* current_time);

hmw_domain_participant_t* hmw_create_domain_participant(hmw_domain_id domain_id,
                                                        hmw_domain_participant_qos_t* qos,
                                                        hmw_domain_participant_listener_t* listener,
                                                        hmw_status_mask_t mask);

hmw_ret_t hmw_delete_domain_participant(hmw_domain_participant_t* participant);

hmw_guid_t hmw_domain_participant_get_guid(hmw_domain_participant_t* participant);

void hmw_domain_participant_listener_set_participant_monitor_callback(
    hmw_domain_participant_listener_t* listener,
    hmw_participant_monitor_callback callback,
    void* callback_data);

#ifdef __cplusplus
}
#endif

#endif  // _HMW_DOMAIN_PARTICIPANT_H_
