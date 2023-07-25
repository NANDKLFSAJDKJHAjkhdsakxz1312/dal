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

#ifndef _HMW_SUBSCRIBER_H_
#define _HMW_SUBSCRIBER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "hmw/ret_type.h"
#include "hmw/base_type.h"
#include "hmw/sample_info.h"
#include "hmw/status.h"
#include "hmw/instance_handle.h"
#include "hmw/string_sequence.h"
#include "hmw/topic.h"
#include "hmw/guid.h"

typedef struct hmw_subscriber_s
{
    void* handle_;
} hmw_subscriber_t;

typedef struct hmw_datareader_s
{
    void* handle_;
    const void* type_support_impl_;
} hmw_datareader_t;

// User must init callbacks' memory to 0 before using.
typedef struct hmw_subscriber_listener_callbacks_s
{
    void (*on_data_on_readers)(hmw_subscriber_t*, void*);
    void (*on_requested_deadline_missed)(hmw_datareader_t*,
                                         hmw_requested_deadline_missed_status_t*,
                                         void*);
    void (*on_requested_incompatible_qos)(hmw_datareader_t*,
                                          hmw_requested_incompatible_qos_status_t*,
                                          void*);
    void (*on_sample_rejected)(hmw_datareader_t*, hmw_sample_rejected_status_t*, void*);
    void (*on_liveliness_changed)(hmw_datareader_t*, hmw_liveliness_changed_status_t*, void*);
    void (*on_data_available)(hmw_datareader_t*, void*);
    void (*on_subscription_matched)(hmw_datareader_t*, hmw_subscription_matched_status_t*, void*);
    void (*on_sample_lost)(hmw_datareader_t*, hmw_sample_lost_status_t*, void*);

    // offer callbacks the ability to access external resources, like binding
    // parameters;
    void* data_;
} hmw_subscriber_listener_callbacks_t;

typedef struct hmw_subscriber_listener_s
{
    void* handle_;
} hmw_subscriber_listener_t;

// User must init callbacks' memory to 0 before using.
typedef struct hmw_datareader_listener_callbacks_s
{
    void (*on_requested_deadline_missed)(hmw_datareader_t*,
                                         hmw_requested_deadline_missed_status_t*,
                                         void*);
    void (*on_requested_incompatible_qos)(hmw_datareader_t*,
                                          hmw_requested_incompatible_qos_status_t*,
                                          void*);
    void (*on_sample_rejected)(hmw_datareader_t*, hmw_sample_rejected_status_t*, void*);
    void (*on_liveliness_changed)(hmw_datareader_t*, hmw_liveliness_changed_status_t*, void*);
    void (*on_data_available)(hmw_datareader_t*, void*);
    void (*on_subscription_matched)(hmw_datareader_t*, hmw_subscription_matched_status_t*, void*);
    void (*on_sample_lost)(hmw_datareader_t*, hmw_sample_lost_status_t*, void*);

    // offer callbacks the ability to access external resources, like binding
    // parameters;
    void* data_;
} hmw_datareader_listener_callbacks_t;

typedef struct hmw_datareader_listener_s
{
    void* handle_;
} hmw_datareader_listener_t;

hmw_subscriber_listener_t*
hmw_create_subscriber_listener(hmw_subscriber_listener_callbacks_t callbacks);
hmw_ret_t hmw_delete_subscriber_listener(hmw_subscriber_listener_t* listener);

hmw_datareader_listener_t*
hmw_create_datareader_listener(hmw_datareader_listener_callbacks_t callbacks);
hmw_ret_t hmw_delete_datareader_listener(hmw_datareader_listener_t* listener);

hmw_ret_t hmw_subscriber_enable(hmw_subscriber_t* sub);
hmw_status_condition hmw_subscriber_get_statuscondition(hmw_subscriber_t* sub);
hmw_status_mask_t hmw_subscriber_get_status_changes(hmw_subscriber_t* sub);
hmw_instance_handle_t hmw_subscriber_get_instance_handle(hmw_subscriber_t* sub);

hmw_datareader_t* hmw_subscriber_create_datareader(hmw_subscriber_t* sub,
                                                   hmw_topic_description_t* topic,
                                                   hmw_datareader_qos_t* qos,
                                                   hmw_datareader_listener_t* listener,
                                                   hmw_status_mask_t mask);
hmw_ret_t hmw_subscriber_delete_datareader(hmw_subscriber_t* sub, hmw_datareader_t* datareader);
hmw_ret_t hmw_subscriber_delete_contained_entities(hmw_subscriber_t* sub);
hmw_datareader_t* hmw_subscriber_lookup_datareader(hmw_subscriber_t* sub,
                                                   const char* topic_name);  // TODO:
hmw_ret_t hmw_subscriber_get_datareaders(hmw_subscriber_t* sub,
                                         DataReaderSeq* readers,
                                         hmw_sample_state_mask_t sample_states,
                                         hmw_view_state_mask_t view_states,
                                         hmw_instance_mask_t instance_states);
hmw_ret_t hmw_subscriber_notify_datareaders(hmw_subscriber_t* sub);
hmw_ret_t hmw_subscriber_set_qos(hmw_subscriber_t* sub, hmw_subscriber_qos_t* qos);
hmw_ret_t hmw_subscriber_get_qos(hmw_subscriber_t* sub, hmw_subscriber_qos_t* qos);
hmw_ret_t hmw_subscriber_set_listener(hmw_subscriber_t* sub,
                                      hmw_subscriber_listener_t* listener,
                                      hmw_status_mask_t mask);
hmw_subscriber_listener_t* hmw_subscriber_get_listener(hmw_subscriber_t* sub);
hmw_ret_t hmw_subscriber_begin_access(hmw_subscriber_t* sub);
hmw_ret_t hmw_subscriber_end_access(hmw_subscriber_t* sub);
hmw_domain_participant_t* hmw_subscriber_get_participant(hmw_subscriber_t* sub);
hmw_ret_t hmw_subscriber_set_default_datareader_qos(hmw_subscriber_t* sub,
                                                    hmw_datareader_qos_t* qos);
hmw_ret_t hmw_subscriber_get_default_datareader_qos(hmw_subscriber_t* sub,
                                                    hmw_datareader_qos_t* qos);
hmw_ret_t hmw_subscriber_copy_from_topic_qos(hmw_subscriber_t* sub,
                                             hmw_datareader_qos_t* datareader_qos,
                                             hmw_topic_qos_t* topic_qos);

hmw_ret_t hmw_datareader_enable(hmw_datareader_t* reader);
hmw_status_condition hmw_datareader_get_statuscondition(hmw_datareader_t* reader);
hmw_status_mask_t hmw_datareader_get_status_changes(hmw_datareader_t* reader);
hmw_instance_handle_t hmw_datareader_get_instance_handle(hmw_datareader_t* reader);
hmw_ret_t hmw_datareader_read(hmw_datareader_t* reader,
                              DataSeq* datas,
                              hmw_sample_info_seq_t* sample_infos,
                              long max_samples,
                              hmw_sample_state_mask_t sample_states,
                              hmw_view_state_mask_t view_states,
                              hmw_instance_mask_t instance_states);
hmw_ret_t hmw_datareader_take(hmw_datareader_t* reader,
                              DataSeq datas,
                              hmw_sample_info_seq_t* sample_infos,
                              long max_samples,
                              hmw_sample_state_mask_t sample_states,
                              hmw_view_state_mask_t view_states,
                              hmw_instance_mask_t instance_states);
hmw_ret_t hmw_datareader_read_w_condition(hmw_datareader_t* reader,
                                          DataSeq datas,
                                          hmw_sample_info_seq_t* sample_infos,
                                          long max_samples,
                                          ReadCondition* a_condition);
hmw_ret_t hmw_datareader_take_w_condition(hmw_datareader_t* reader,
                                          DataSeq datas,
                                          hmw_sample_info_seq_t* sample_infos,
                                          long max_samples,
                                          ReadCondition* a_condition);
hmw_ret_t hmw_datareader_read_next_sample(hmw_datareader_t* reader,
                                          hmw_data data_value,
                                          hmw_sample_info_t* sample_info);
hmw_ret_t hmw_datareader_take_next_sample(hmw_datareader_t* reader,
                                          hmw_data data_value,
                                          hmw_sample_info_t* sample_info);
hmw_ret_t hmw_datareader_read_instance(hmw_datareader_t* reader,
                                       DataSeq datas,
                                       hmw_sample_info_seq_t* sample_infos,
                                       long max_samples,
                                       hmw_instance_handle_t a_handle,
                                       hmw_sample_state_mask_t sample_states,
                                       hmw_view_state_mask_t view_states,
                                       hmw_instance_mask_t instance_states);
hmw_ret_t hmw_datareader_take_instance(hmw_datareader_t* reader,
                                       DataSeq datas,
                                       hmw_sample_info_seq_t* sample_infos,
                                       long max_samples,
                                       hmw_instance_handle_t a_handle,
                                       hmw_sample_state_mask_t sample_states,
                                       hmw_view_state_mask_t view_states,
                                       hmw_instance_mask_t instance_states);
hmw_ret_t hmw_datareader_read_next_instance(hmw_datareader_t* reader,
                                            DataSeq datas,
                                            hmw_sample_info_seq_t* sample_infos,
                                            long max_samples,
                                            hmw_instance_handle_t previous_handle,
                                            hmw_sample_state_mask_t sample_states,
                                            hmw_view_state_mask_t view_states,
                                            hmw_instance_mask_t instance_states);
hmw_ret_t hmw_datareader_take_next_instance(hmw_datareader_t* reader,
                                            DataSeq datas,
                                            hmw_sample_info_seq_t* sample_infos,
                                            long max_samples,
                                            hmw_instance_handle_t previous_handle,
                                            hmw_sample_state_mask_t sample_states,
                                            hmw_view_state_mask_t view_states,
                                            hmw_instance_mask_t instance_states);
hmw_ret_t hmw_datareader_read_next_instance_w_condition(hmw_datareader_t* reader,
                                                        DataSeq datas,
                                                        hmw_sample_info_seq_t* sample_infos,
                                                        long max_samples,
                                                        hmw_instance_handle_t previous_handle,
                                                        ReadCondition* a_condition);
hmw_ret_t hmw_datareader_take_next_instance_w_condition(hmw_datareader_t* reader,
                                                        DataSeq datas,
                                                        hmw_sample_info_seq_t* sample_infos,
                                                        long max_samples,
                                                        hmw_instance_handle_t previous_handle,
                                                        ReadCondition* a_condition);
hmw_ret_t hmw_datareader_return_loan(hmw_datareader_t* reader,
                                     DataSeq datas,
                                     hmw_sample_info_seq_t* sample_infos);
hmw_ret_t hmw_datareader_get_key_value(hmw_datareader_t* reader,
                                       hmw_data key_holder,
                                       hmw_instance_handle_t handle);
hmw_instance_handle_t hmw_datareader_lookup_instance(hmw_datareader_t* reader, hmw_data instance_data);
ReadCondition* hmw_datareader_create_readcondition(hmw_datareader_t* reader,
                                                   hmw_sample_state_mask_t sample_states,
                                                   hmw_view_state_mask_t view_states,
                                                   hmw_instance_mask_t instance_states);
QueryCondition* hmw_datareader_create_querycondition(hmw_datareader_t* reader,
                                                     hmw_sample_state_mask_t sample_states,
                                                     hmw_view_state_mask_t view_states,
                                                     hmw_instance_mask_t instance_states,
                                                     const char* query_expression,
                                                     hmw_stringseq_t* query_parameters);
hmw_ret_t hmw_datareader_delete_readcondition(hmw_datareader_t* reader, ReadCondition* a_condition);
hmw_ret_t hmw_datareader_delete_contained_entities(hmw_datareader_t* reader);
hmw_ret_t hmw_datareader_set_qos(hmw_datareader_t* reader, hmw_datareader_qos_t qos);
hmw_ret_t hmw_datareader_get_qos(hmw_datareader_t* reader, hmw_datareader_qos_t qos);
hmw_ret_t hmw_datareader_set_listener(hmw_datareader_t* reader,
                                      hmw_datareader_listener_t* listener,
                                      hmw_status_mask_t mask);
hmw_datareader_listener_t* hmw_datareader_get_listener(hmw_datareader_t* reader);
hmw_topic_description_t* hmw_datareader_get_topicdescription(hmw_datareader_t* reader);
hmw_subscriber_t* hmw_datareader_get_subscriber(hmw_datareader_t* reader);
hmw_ret_t hmw_datareader_get_sample_rejected_status(hmw_datareader_t* reader,
                                                    hmw_sample_rejected_status_t status);
hmw_ret_t hmw_datareader_get_liveliness_changed_status(hmw_datareader_t* reader,
                                                       hmw_liveliness_changed_status_t status);
hmw_ret_t
hmw_datareader_get_requested_deadline_missed_status(hmw_datareader_t* reader,
                                                    hmw_requested_deadline_missed_status_t status);
hmw_ret_t hmw_datareader_get_requested_incompatible_qos_status(
    hmw_datareader_t* reader, hmw_requested_incompatible_qos_status_t status);
hmw_ret_t hmw_datareader_get_subscription_matched_status(hmw_datareader_t* reader,
                                                         hmw_subscription_matched_status_t status);
hmw_ret_t hmw_datareader_get_sample_lost_status(hmw_datareader_t* reader,
                                                hmw_sample_lost_status_t status);
hmw_ret_t hmw_datareader_wait_for_historical_data(hmw_datareader_t* reader,
                                                  hmw_duration_t* max_wait);
hmw_ret_t hmw_datareader_get_matched_publications(hmw_datareader_t* reader,
                                                  InstanceHandleSeq publication_handles);
hmw_ret_t hmw_datareader_get_matched_publication_data(hmw_datareader_t* reader,
                                                      PublicationBuiltinTopicData* publication_data,
                                                      hmw_instance_handle_t publication_handle);

hmw_guid_t hmw_datareader_get_guid(hmw_datareader_t* reader);

#ifdef __cplusplus
}
#endif

#endif  // _HMW_SUBSCRIBER_H_
