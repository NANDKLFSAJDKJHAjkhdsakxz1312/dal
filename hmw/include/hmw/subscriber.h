#ifndef HMW_SUBSCRIBER_H_
#define HMW_SUBSCRIBER_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "hmw/ret_type.h"
#include "hmw/base_type.h"
#include "hmw/status.h"

typedef struct hmw_subscriber_s {
    void * handle_;
} hmw_subscriber_t;

typedef struct hmw_datareader_s {
    void * handle_;
} hmw_datareader_t;

typedef struct hmw_subscriber_listener_s
{
    void * handle_;
    void (* on_data_on_readers)(hmw_subscriber_t *);
    void (* on_requested_deadline_missed)(hmw_datareader_t *,
        RequestedDeadlineMissedStatus_t *);
    void (* on_requested_incompatible_qos)(hmw_datareader_t *,
        RequestedIncompatibleQosStatus_t *);
    void (* on_sample_rejected)(hmw_datareader_t *,
        SampleRejectedStatus_t *);
    void (* on_liveliness_changed)(hmw_datareader_t *,
        LivelinessChangedStatus_t *);
    void (* on_data_available)(hmw_datareader_t *);
    void (* on_subscription_matched)(hmw_datareader_t *,
        SubscriptionMatchedStatus_t *);
    void (* on_sample_lost)(hmw_datareader_t *,
        SampleLostStatus_t *);
} hmw_subscriber_listener_t;

typedef struct hmw_datareader_listener_s
{
    void * handle_;
    void (* on_requested_deadline_missed)(hmw_datareader_t *,
        RequestedDeadlineMissedStatus_t *);
    void (* on_requested_incompatible_qos)(hmw_datareader_t *,
        RequestedIncompatibleQosStatus_t *);
    void (* on_sample_rejected)(hmw_datareader_t *,
        SampleRejectedStatus_t *);
    void (* on_liveliness_changed)(hmw_datareader_t *,
        LivelinessChangedStatus_t *);
    void (* on_data_available)(hmw_datareader_t *);
    void (* on_subscription_matched)(hmw_datareader_t *,
        SubscriptionMatchedStatus_t *);
    void (* on_sample_lost)(hmw_datareader_t *,
        SampleLostStatus_t *);
} hmw_datareader_listener_t;

hmw_ReturnCode_t hmw_subscriber_enable(hmw_subscriber_t * sub);
StatusCondition hmw_subscriber_get_statuscondition(hmw_subscriber_t * sub);
StatusMask_t hmw_subscriber_get_status_changes(hmw_subscriber_t * sub);
InstanceHandle_t hmw_subscriber_get_instance_handle(hmw_subscriber_t * sub);

hmw_datareader_t * hmw_subscriber_create_datareader(
    hmw_subscriber_t * sub,
    hmw_topic_description_t * topic,
    DataReaderQos_t * qos,
    hmw_datareader_listener_t * listener,
    StatusMask_t mask);
hmw_ReturnCode_t hmw_subscriber_delete_datareader(
    hmw_subscriber_t * sub,
    hmw_datareader_t * datareader);
hmw_ReturnCode_t hmw_subscriber_delete_contained_entities(hmw_subscriber_t * sub);
hmw_datareader_t * hmw_subscriber_lookup_datareader(
    hmw_subscriber_t * sub,
    STRING topic_name); // TODO
hmw_ReturnCode_t hmw_subscriber_get_datareaders(
    hmw_subscriber_t * sub,
    DataReaderSeq * readers,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
hmw_ReturnCode_t hmw_subscriber_notify_datareaders(hmw_subscriber_t * sub);
hmw_ReturnCode_t hmw_subscriber_set_qos(
    hmw_subscriber_t * sub,
    SubscriberQos_t * qos);
hmw_ReturnCode_t hmw_subscriber_get_qos(
    hmw_subscriber_t * sub,
    SubscriberQos_t * qos);
hmw_ReturnCode_t hmw_subscriber_set_listener(
    hmw_subscriber_t * sub,
    hmw_subscriber_listener_t * listener,
    StatusMask_t mask);
hmw_subscriber_listener_t * hmw_subscriber_get_listener(hmw_subscriber_t * sub);
hmw_ReturnCode_t hmw_subscriber_begin_access(hmw_subscriber_t * sub);
hmw_ReturnCode_t hmw_subscriber_end_access(hmw_subscriber_t * sub);
hmw_domain_participant_t * hmw_subscriber_get_participant(hmw_subscriber_t * sub);
hmw_ReturnCode_t hmw_subscriber_set_default_datareader_qos(
    hmw_subscriber_t * sub,
    DataReaderQos_t * qos);
hmw_ReturnCode_t hmw_subscriber_get_default_datareader_qos(
    hmw_subscriber_t * sub,
    DataReaderQos_t * qos);
hmw_ReturnCode_t hmw_subscriber_copy_from_topic_qos(
    hmw_subscriber_t * sub,
    DataReaderQos_t * datareader_qos,
    TopicQos_t * topic_qos);

hmw_ReturnCode_t hmw_datareader_enable(hmw_datareader_t * reader);
StatusCondition hmw_datareader_get_statuscondition(hmw_datareader_t * reader);
StatusMask_t hmw_datareader_get_status_changes(hmw_datareader_t * reader);
InstanceHandle_t hmw_datareader_get_instance_handle(hmw_datareader_t * reader);
hmw_ReturnCode_t hmw_datareader_read(
    hmw_datareader_t * reader,
    DataSeq * datas,
    SampleInfoSeq * sample_infos,
    long max_samples,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
hmw_ReturnCode_t hmw_datareader_take(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq * sample_infos,
    long max_samples,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
hmw_ReturnCode_t hmw_datareader_read_w_condition(
    hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq * sample_infos,
    long max_samples,
    ReadCondition * a_condition);
hmw_ReturnCode_t hmw_datareader_take_w_condition(
    hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq * sample_infos,
    long max_samples,
    ReadCondition * a_condition);
hmw_ReturnCode_t hmw_datareader_read_next_sample(
    hmw_datareader_t * reader,
    Data data_values,
    SampleInfo_t sample_info);
hmw_ReturnCode_t hmw_datareader_take_next_sample(
    hmw_datareader_t * reader,
    Data data_values,
    SampleInfo_t sample_info);
hmw_ReturnCode_t hmw_datareader_read_instance(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq * sample_infos,
    long max_samples,
    InstanceHandle_t a_handle,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
hmw_ReturnCode_t hmw_datareader_take_instance(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq * sample_infos,
    long max_samples,
    InstanceHandle_t a_handle,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
hmw_ReturnCode_t hmw_datareader_read_next_instance(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq * sample_infos,
    long max_samples,
    InstanceHandle_t previous_handle,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
hmw_ReturnCode_t hmw_datareader_take_next_instance(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq * sample_infos,
    long max_samples,
    InstanceHandle_t previous_handle,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
hmw_ReturnCode_t hmw_datareader_read_next_instance_w_condition(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq * sample_infos,
    long max_samples,
    InstanceHandle_t previous_handle,
    ReadCondition * a_condition);
hmw_ReturnCode_t hmw_datareader_take_next_instance_w_condition(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq * sample_infos,
    long max_samples,
    InstanceHandle_t previous_handle,
    ReadCondition * a_condition);
hmw_ReturnCode_t hmw_datareader_return_loan(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq * sample_infos);
hmw_ReturnCode_t hmw_datareader_get_key_value(hmw_datareader_t * reader,
    Data key_holder,
    InstanceHandle_t handle);
InstanceHandle_t hmw_datareader_lookup_instance(hmw_datareader_t * reader,
    Data instance_data);
ReadCondition * hmw_datareader_create_readcondition(hmw_datareader_t * reader,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
QueryCondition * hmw_datareader_create_querycondition(hmw_datareader_t * reader,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states,
    STRING query_expression,
    STRINGSeq query_parameters);
hmw_ReturnCode_t hmw_datareader_delete_readcondition(hmw_datareader_t * reader,
    ReadCondition * a_condition);
hmw_ReturnCode_t hmw_datareader_delete_contained_entities(hmw_datareader_t * reader);
hmw_ReturnCode_t hmw_datareader_set_qos(
    hmw_datareader_t * reader,
    DataReaderQos_t qos);
hmw_ReturnCode_t hmw_datareader_get_qos(
    hmw_datareader_t * reader,
    DataReaderQos_t qos);
hmw_ReturnCode_t hmw_datareader_set_listener(
    hmw_datareader_t * reader,
    hmw_datareader_listener_t * listener,
    StatusMask_t mask);
hmw_datareader_listener_t * hmw_datareader_get_listener(hmw_datareader_t * reader);
hmw_topic_description_t * hmw_datareader_get_topicdescription(hmw_datareader_t * reader);
hmw_subscriber_t * hmw_datareader_get_subscriber(hmw_datareader_t * reader);
hmw_ReturnCode_t hmw_datareader_get_sample_rejected_status(
    hmw_datareader_t * reader,
    SampleRejectedStatus_t status);
hmw_ReturnCode_t hmw_datareader_get_liveliness_changed_status(
    hmw_datareader_t * reader,
    LivelinessChangedStatus_t status);
hmw_ReturnCode_t hmw_datareader_get_requested_deadline_missed_status(
    hmw_datareader_t * reader,
    RequestedDeadlineMissedStatus_t status);
hmw_ReturnCode_t hmw_datareader_get_requested_incompatible_qos_status(
    hmw_datareader_t * reader,
    RequestedIncompatibleQosStatus_t status);
hmw_ReturnCode_t hmw_datareader_get_subscription_matched_status(
    hmw_datareader_t * reader,
    SubscriptionMatchedStatus_t status);
hmw_ReturnCode_t hmw_datareader_get_sample_lost_status(
    hmw_datareader_t * reader,
    SampleLostStatus_t status);
hmw_ReturnCode_t hmw_datareader_wait_for_historical_data(
    hmw_datareader_t * reader,
    hmw_duration_t * max_wait);
hmw_ReturnCode_t hmw_datareader_get_matched_publications(
    hmw_datareader_t * reader,
    InstanceHandleSeq publication_handles);
hmw_ReturnCode_t hmw_datareader_get_matched_publication_data(
    hmw_datareader_t * reader,
    PublicationBuiltinTopicData * publication_data,
    InstanceHandle_t publication_handle);

#ifdef __cplusplus
}
#endif

#endif  // HMW_SUBSCRIBER_H_
