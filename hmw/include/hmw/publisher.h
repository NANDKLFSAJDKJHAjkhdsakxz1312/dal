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

#ifndef _HMW_PUBLISHER_H_
#define _HMW_PUBLISHER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "hmw/ret_type.h"
#include "hmw/base_type.h"
#include "hmw/status.h"
#include "hmw/instance_handle.h"
#include "hmw/topic.h"
#include "hmw/guid.h"
#include "hmw/write_params.h"

typedef struct hmw_publisher_s
{
    void* handle_;
} hmw_publisher_t;

typedef struct hmw_datawriter_s
{
    void* handle_;
    const void* type_support_impl_;
} hmw_datawriter_t;

// User must init callbacks' memory to 0 before using.
typedef struct hmw_publisher_listener_callbacks_s
{
    void (*on_offered_deadline_missed)(hmw_datawriter_t*,
                                       hmw_offered_deadline_missed_status_t*,
                                       void*);
    void (*on_offered_incompatible_qos)(hmw_datawriter_t*,
                                        hmw_offered_incompatible_qos_status_t*,
                                        void*);
    void (*on_liveliness_lost)(hmw_datawriter_t*, hmw_liveliness_lost_status_t*, void*);
    void (*on_publication_matched)(hmw_datawriter_t*, hmw_publication_matched_status_t*, void*);

    // offer callbacks the ability to access external resources, like binding
    // parameters;
    void* data_;
} hmw_publisher_listener_callbacks_t;

typedef struct hmw_publisher_listener_s
{
    void* handle_;
} hmw_publisher_listener_t;

// User must init callbacks' memory to 0 before using.
typedef struct hmw_datawriter_listener_callbacks_s
{
    void (*on_offered_deadline_missed)(hmw_datawriter_t*,
                                       hmw_offered_deadline_missed_status_t*,
                                       void*);
    void (*on_offered_incompatible_qos)(hmw_datawriter_t*,
                                        hmw_offered_incompatible_qos_status_t*,
                                        void*);
    void (*on_liveliness_lost)(hmw_datawriter_t*, hmw_liveliness_lost_status_t*, void*);
    void (*on_publication_matched)(hmw_datawriter_t*, hmw_publication_matched_status_t*, void*);

    // offer callbacks the ability to access external resources, like binding
    // parameters;
    void* data_;
} hmw_datawriter_listener_callbacks_t;

typedef struct hmw_datawriter_listener_s
{
    void* handle_;
} hmw_datawriter_listener_t;

hmw_publisher_listener_t*
hmw_create_publisher_listener(hmw_publisher_listener_callbacks_t callbacks);
hmw_ret_t hmw_delete_publisher_listener(hmw_publisher_listener_t* listener);

hmw_datawriter_listener_t*
hmw_create_datawriter_listener(hmw_datawriter_listener_callbacks_t callbacks);
hmw_ret_t hmw_delete_datawriter_listener(hmw_datawriter_listener_t* listener);

hmw_ret_t hmw_publisher_enable(hmw_publisher_t* pub);
hmw_status_condition* hmw_publisher_get_statuscondition(hmw_publisher_t* pub);
hmw_status_mask_t hmw_publisher_get_status_changes(hmw_publisher_t* pub);
hmw_instance_handle_t hmw_publisher_get_instance_handle(hmw_publisher_t* pub);

hmw_datawriter_t* hmw_publisher_create_datawriter(hmw_publisher_t* pub,
                                                  hmw_topic_t* topic,
                                                  hmw_datawriter_qos_t* qos,
                                                  hmw_datawriter_listener_t* listener,
                                                  hmw_status_mask_t mask);
hmw_ret_t hmw_publisher_delete_datawriter(hmw_publisher_t* pub, hmw_datawriter_t* writer);
hmw_datawriter_t* hmw_publisher_lookup_datawriter(hmw_publisher_t* pub, const char* topic_name);

hmw_ret_t hmw_publisher_delete_contained_entities(hmw_publisher_t* pub);
hmw_ret_t hmw_publisher_set_qos(hmw_publisher_t* pub, hmw_publisher_qos_t* qos);
hmw_ret_t hmw_publisher_get_qos(hmw_publisher_t* pub, hmw_publisher_qos_t* qos);
hmw_ret_t hmw_publisher_set_listener(hmw_publisher_t* pub,
                                     hmw_publisher_listener_t listener,
                                     hmw_status_mask_t mask);
hmw_publisher_listener_t* hmw_publisher_get_listener(hmw_publisher_t* pub);
hmw_ret_t hmw_publisher_suspend_publications(hmw_publisher_t* pub);
hmw_ret_t hmw_publisher_resume_publications(hmw_publisher_t* pub);
hmw_ret_t hmw_publisher_begin_coherent_changes(hmw_publisher_t* pub);
hmw_ret_t hmw_publisher_end_coherent_changes(hmw_publisher_t* pub);
hmw_ret_t hmw_publisher_wait_for_acknowledgments(hmw_publisher_t* pub, hmw_duration_t max_wait);
hmw_domain_participant_t* hmw_publisher_get_participant(hmw_publisher_t* pub);
hmw_ret_t hmw_publisher_set_default_datawriter_qos(hmw_publisher_t* pub, hmw_datawriter_qos_t qos);
hmw_ret_t hmw_publisher_get_default_datawriter_qos(hmw_publisher_t* pub, hmw_datawriter_qos_t* qos);
hmw_ret_t hmw_publisher_copy_from_topic_qos(hmw_publisher_t* pub,
                                            hmw_datawriter_qos_t* writer_qos,
                                            hmw_topic_qos_t a_topic_qos);

hmw_ret_t hmw_datawriter_enable(hmw_datawriter_t* writer);
hmw_status_condition hmw_datawriter_get_statuscondition(hmw_datawriter_t* writer);
hmw_status_mask_t hmw_datawriter_get_status_changes(hmw_datawriter_t* writer);
hmw_instance_handle_t hmw_datawriter_get_instance_handle(hmw_datawriter_t* writer);
hmw_instance_handle_t hmw_datawriter_register_instance(hmw_datawriter_t* writer,
                                                       hmw_data instance_data);
hmw_instance_handle_t hmw_datawriter_register_instance_w_timestamp(hmw_datawriter_t* writer,
                                                                   hmw_data instance_data,
                                                                   hmw_time_t* source_timestamp);
hmw_ret_t hmw_datawriter_hmw_datawriter_unregister_instance(hmw_datawriter_t* writer,
                                                            hmw_data instance_data,
                                                            hmw_instance_handle_t handle);
hmw_ret_t hmw_datawriter_unregister_instance_w_timestamp(hmw_datawriter_t* writer,
                                                         hmw_data instance_data,
                                                         hmw_instance_handle_t handle,
                                                         hmw_time_t* source_timestamp);
hmw_ret_t
hmw_datawriter_write(hmw_datawriter_t* writer, hmw_data instance_data, hmw_instance_handle_t handle);
// only used in fastdds
hmw_ret_t hmw_datawriter_write_with_params(hmw_datawriter_t* writer,
                                           hmw_data data,
                                           hmw_write_params_t* write_params);
hmw_ret_t hmw_datawriter_write_w_timestamp(hmw_datawriter_t* writer,
                                           hmw_data instance_data,
                                           hmw_instance_handle_t handle,
                                           hmw_time_t* source_timestamp);
hmw_ret_t hmw_datawriter_dispose(hmw_datawriter_t* writer,
                                 hmw_data instance_data,
                                 hmw_instance_handle_t instance_handle);
hmw_ret_t hmw_datawriter_dispose_w_timestamp(hmw_datawriter_t* writer,
                                             hmw_data instance_data,
                                             hmw_instance_handle_t instance_handle,
                                             hmw_time_t* source_timestamp);
hmw_ret_t hmw_datawriter_get_key_value(hmw_datawriter_t* writer,
                                       hmw_data key_holder,
                                       hmw_instance_handle_t handle);
hmw_instance_handle_t hmw_datawriter_lookup_instance(hmw_datawriter_t* writer, hmw_data instance_data);
hmw_ret_t hmw_datawriter_set_qos(hmw_datawriter_t* writer, hmw_datawriter_qos_t qos);
hmw_ret_t hmw_datawriter_get_qos(hmw_datawriter_t* writer, hmw_datawriter_qos_t* qos);
hmw_ret_t hmw_datawriter_set_listener(hmw_datawriter_t* writer,
                                      hmw_datawriter_listener_t* listener,
                                      hmw_status_mask_t mask);
hmw_datawriter_listener_t* hmw_datawriter_get_listener(hmw_datawriter_t* writer);
hmw_topic_t* hmw_datawriter_get_topic(hmw_datawriter_t* writer);
hmw_publisher_t hmw_datawriter_get_publisher(hmw_datawriter_t* writer);
hmw_ret_t hmw_datawriter_wait_for_acknowledgments(hmw_datawriter_t* writer,
                                                  hmw_duration_t* max_wait);
// Access the status
hmw_ret_t hmw_datawriter_get_liveliness_lost_status(hmw_datawriter_t* writer,
                                                    hmw_liveliness_lost_status_t* status);
hmw_ret_t
hmw_datawriter_get_offered_deadline_missed_status(hmw_datawriter_t* writer,
                                                  hmw_offered_deadline_missed_status_t* status);
hmw_ret_t
hmw_datawriter_get_offered_incompatible_qos_status(hmw_datawriter_t* writer,
                                                   hmw_offered_incompatible_qos_status_t* status);
hmw_ret_t hmw_datawriter_get_publication_matched_status(hmw_datawriter_t* writer,
                                                        hmw_publication_matched_status_t* status);
hmw_ret_t hmw_datawriter_get_matched_subscriptions(hmw_datawriter_t* writer,
                                                   InstanceHandleSeq* subscription_handles);
hmw_ret_t
hmw_datawriter_get_matched_subscription_data(hmw_datawriter_t* writer,
                                             SubscriptionBuiltinTopicData* subscription_data,
                                             hmw_instance_handle_t subscription_handle);
hmw_ret_t hmw_datawriter_assert_liveliness(hmw_datawriter_t* writer);

hmw_guid_t hmw_datawriter_get_guid(hmw_datawriter_t* writer);

#ifdef __cplusplus
}
#endif

#endif  // _HMW_PUBLISHER_H_
