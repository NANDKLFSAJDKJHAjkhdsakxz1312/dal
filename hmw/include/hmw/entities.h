#ifndef __HMW_ENTITIES_TYPE__
#define __HMW_ENTITIES_TYPE__

#include "base_type.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef SEQUENCE(InstanceHandle_t, 1024) InstanceHandleSeq;
typedef SEQUENCE(Data, 1024) DataSeq;
typedef SEQUENCE(SampleInfo, 1024) SampleInfoSeq;
typedef SEQUENCE(DataReaderInfo, 1024) DataReaderSeq;

typedef struct hmw_domain_participant_s
{
    void * handle_ = NULL;
} hmw_domain_participant_t;
ReturnCode_t hmw_domain_participant_enable(hmw_domain_participant_t * entity);
StatusCondition hmw_domain_participant_get_statuscondition(hmw_domain_participant_t * entity);
StatusMask hmw_domain_participant_get_status_changes(hmw_domain_participant_t * entity);
InstanceHandle_t hmw_domain_participant_get_instance_handle(hmw_domain_participant_t * entity);
// Factory interfaces
hmw_publisher_t hmw_domain_participant_create_publisher(
    hmw_domain_participant_t * participant,
    PublisherQos qos,
    hmw_publisher_listener_t * listener,
    StatusMask mask);
ReturnCode_t hmw_domain_participant_delete_publisher(
    hmw_domain_participant_t * participant,
    hmw_publisher_t pub);
hmw_subscriber_t * hmw_domain_participant_create_subscriber(
    hmw_domain_participant_t * participant,
    SubscriberQos qos,
    hmw_subscriber_listener_t * sub_listener,
    StatusMask mask);
ReturnCode_t hmw_domain_participant_delete_subscriber(
    hmw_domain_participant_t * participant,
    hmw_subscriber_t * sub);
hmw_subscriber_t * hmw_domain_participant_get_builtin_subscriber(hmw_domain_participant_t * part);
hmw_topic_t * hmw_domain_participant_create_topic(
    STRING topic_name,
    STRING type_name,
    TopicQos qos,
    hmw_topic_listener_t * listener,
    StatusMask mask);
ReturnCode_t hmw_domain_participant_delete_topic(
    hmw_domain_participant_t * participant,
    hmw_topic_t * topic);
hmw_topic_t * hmw_domain_participant_find_topic(hmw_domain_participant_t * participant,
    STRING topic_name,
    Duration_t timeout);
TopicDescription hmw_domain_participant_lookup_topicdescription(
    hmw_domain_participant_t * participant,
    STRING name);
ContentFilteredTopic hmw_domain_participant_create_contentfilteredtopic(
    hmw_domain_participant_t * participant,
    STRING name,
    hmw_topic_t * related_topic, 
    STRING filter_expression,
    SEQUENCE(STRING, 255) expression_parameters);
ReturnCode_t hmw_domain_participant_delete_contentfilteredtopic(
    hmw_domain_participant_t * participant,
    ContentFilteredTopic contentfilteredtopic);
MultiTopic hmw_domain_participant_create_multitopic(
    hmw_domain_participant_t * participant,
    STRING name,
    STRING type_name, 
    STRING subscription_expression,
    SEQUENCE(STRING, 255) expression_parameters);
ReturnCode_t hmw_domain_participant_delete_multitopic(
    hmw_domain_participant_t * participant,
    MultiTopic multitopic);
ReturnCode_t hmw_domain_participant_delete_contained_entities(hmw_domain_participant_t * part);
ReturnCode_t hmw_domain_participant_set_qos(
    hmw_domain_participant_t * participant,
    DomainParticipantQos qos);
ReturnCode_t hmw_domain_participant_get_qos(DomainParticipantQos * qos);
ReturnCode_t hmw_domain_participant_set_listener(
    hmw_domain_participant_t * participant,
    hmw_domain_participant_listener_t * listener,
    StatusMask mask);
hmw_domain_participant_listener_t * hmw_domain_participant_get_listener(hmw_domain_participant_t * part);
ReturnCode_t hmw_domain_participant_ignore_participant(
    hmw_domain_participant_t * participant,
    InstanceHandle_t handle);
ReturnCode_t hmw_domain_participant_ignore_topic(
    hmw_domain_participant_t * participant,
    InstanceHandle_t handle);
ReturnCode_t hmw_domain_participant_ignore_publication(
    hmw_domain_participant_t * participant,
    InstanceHandle_t handle);
ReturnCode_t hmw_domain_participant_ignore_subscription(
    hmw_domain_participant_t * participant,
    InstanceHandle_t handle);
DomainId_t hmw_domain_participant_get_domain_id(hmw_domain_participant_t * part);
ReturnCode_t hmw_domain_participant_assert_liveliness(hmw_domain_participant_t * part);
ReturnCode_t hmw_domain_participant_set_default_publisher_qos(
    hmw_domain_participant_t * participant,
    PublisherQos qos);
ReturnCode_t hmw_domain_participant_get_default_publisher_qos(
    hmw_domain_participant_t * participant,
    PublisherQos * qos);
ReturnCode_t hmw_domain_participant_set_default_subscriber_qos(
    hmw_domain_participant_t * participant,
    SubscriberQos qos);
ReturnCode_t hmw_domain_participant_get_default_subscriber_qos(
    hmw_domain_participant_t * participant,
    SubscriberQos * qos);
ReturnCode_t hmw_domain_participant_set_default_topic_qos(
    hmw_domain_participant_t * participant,
    TopicQos qos);
ReturnCode_t hmw_domain_participant_get_default_topic_qos(
    hmw_domain_participant_t * participant,
    TopicQos * qos);
ReturnCode_t hmw_domain_participant_get_discovered_participants(
    hmw_domain_participant_t * participant,
    InstanceHandleSeq * participant_handles);
ReturnCode_t hmw_domain_participant_get_discovered_participant_data(
    hmw_domain_participant_t * participant,
    ParticipantBuiltinTopicData * participant_data,
    InstanceHandle_t participant_handle);
ReturnCode_t hmw_domain_participant_get_discovered_topics(
    hmw_domain_participant_t * participant,
    InstanceHandleSeq topic_handles);
ReturnCode_t hmw_domain_participant_get_discovered_topic_data(
    hmw_domain_participant_t * participant,
    TopicBuiltinTopicData * topic_data,
    InstanceHandle_t * topic_handle);
boolean hmw_domain_participant_contains_entity(
    hmw_domain_participant_t * participant,
    InstanceHandle_t a_handle);
ReturnCode_t hmw_domain_participant_get_current_time(
    hmw_domain_participant_t * participant,
    Time_t * current_time);


typedef struct hmw_domain_participant_factory_s
{
    void * handle_ = NULL;
} hmw_domain_participant_factory_t;

hmw_domain_participant_t * hmw_domain_participant_factory_create_participant(
    hmw_domain_participant_factory_t * factory,
    DomainId_t domain_id, DomainParticipantQos qos,
    hmw_domain_participant_listener_t * listener,
    StatusMask mask);
ReturnCode_t hmw_domain_participant_factory_delete_participant(
    hmw_domain_participant_factory_t * factory,
    hmw_domain_participant_t * a_participant);
hmw_domain_participant_t * hmw_domain_participant_factory_lookup_participant(
    hmw_domain_participant_factory_t * factory,
    DomainId_t domain_id);
ReturnCode_t hmw_domain_participant_factory_set_default_participant_qos(
    hmw_domain_participant_factory_t * factory,
    DomainParticipantQos qos);
ReturnCode_t hmw_domain_participant_factory_get_default_participant_qos(
    hmw_domain_participant_factory_t * factory,
    DomainParticipantQos * qos);
ReturnCode_t hmw_domain_participant_factory_set_qos(
    hmw_domain_participant_factory_t * factory,
    DomainParticipantFactoryQos qos);
ReturnCode_t hmw_domain_participant_factory_get_qos(
    hmw_domain_participant_factory_t * factory,
    DomainParticipantFactoryQos * qos);

typedef struct hmw_type_support_s
{
    void * handle_;
} hmw_type_support_t;

ReturnCode_t hmw_type_support_register_type(
    hmw_type_support_t * ts,
    hmw_domain_participant_t * participant,
    STRING type_name);
STRING hmw_type_support_get_type_name(hmw_type_support_t * ts);

struct hmw_topic_description_s
{
    STRING type_name;
    STRING name;
    hmw_domain_participant_t * participant;
} hmw_topic_description_t;

struct hmw_topic_s
{
    hmw_topic_description_t * desc;
} hmw_topic_t;

ReturnCode_t hmw_topic_enable(hmw_topic_t * topic);
StatusCondition hmw_topic_get_statuscondition(hmw_topic_t * topic);
StatusMask hmw_topic_get_status_changes(hmw_topic_t * topic);
InstanceHandle_t hmw_topic_get_instance_handle(hmw_topic_t * topic);
ReturnCode_t hmw_topic_set_qos(hmw_topic_t * topic, TopicQos qos);
ReturnCode_t hmw_topic_get_qos(hmw_topic_t * topic, TopicQos * qos);
ReturnCode_t hmw_topic_set_listener(hmw_topic_t * topic, hmw_topic_listener_t * listener, StatusMask mask);
hmw_topic_listener_t * hmw_topic_get_listener(hmw_topic_t * topic);
// Access the status
ReturnCode_t hmw_topic_get_inconsistent_topic_status(hmw_topic_t * topic, InconsistentTopicStatus * a_status);

// interface ContentFilteredTopic : TopicDescription
// {
//     string get_filter_expression();
//     ReturnCode_t get_expression_parameters(
//         inout StringSeq);
//     ReturnCode_t set_expression_parameters(
//         in StringSeq expression_parameters);
//     Topic get_related_topic();
// };
// interface MultiTopic : TopicDescription
// {
//     string get_subscription_expression();
//     ReturnCode_t get_expression_parameters(
//         inout StringSeq);
//     ReturnCode_t set_expression_parameters(
//         in StringSeq expression_parameters);
// };
// ----------------------------------------------------------------------
typedef struct hmw_publisher_s
{
    void * handle = NULL;
} hmw_publisher_t;

ReturnCode_t hmw_publisher_enable(hmw_publisher_t * pub);
StatusCondition * hmw_publisher_get_statuscondition(hmw_publisher_t * pub);
StatusMask hmw_publisher_get_status_changes(hmw_publisher_t * pub);
InstanceHandle_t hmw_publisher_get_instance_handle(hmw_publisher_t * pub);
hmw_datawriter_t * hmw_publisher_create_datawriter(
    hmw_publisher_t * pub,
    hmw_topic_t * topic, 
    DataWriterQos qos,
    hmw_datawriter_listener_t * listener,
    StatusMask mask);
ReturnCode_t hmw_publisher_delete_datawriter(
    hmw_publisher_t * pub,
    hmw_datawriter_t writer);
hmw_datawriter_t * hmw_publisher_lookup_datawriter(
    hmw_publisher_t * pub,
    STRING topic_name);

ReturnCode_t hmw_publisher_delete_contained_entities(hmw_publisher_t * pub);
ReturnCode_t hmw_publisher_set_qos(hmw_publisher_t * pub, PublisherQos * qos);
ReturnCode_t hmw_publisher_get_qos(hmw_publisher_t * pub, PublisherQos * qos);
ReturnCode_t hmw_publisher_set_listener(
    hmw_publisher_t * pub,
    hmw_publisher_listener_t listener,
    StatusMask mask);
hmw_publisher_listener_t * hmw_publisher_get_listener(hmw_publisher_t * pub);
ReturnCode_t hmw_publisher_suspend_publications(hmw_publisher_t * pub);
ReturnCode_t hmw_publisher_resume_publications(hmw_publisher_t * pub);
ReturnCode_t hmw_publisher_begin_coherent_changes(hmw_publisher_t * pub);
ReturnCode_t hmw_publisher_end_coherent_changes(hmw_publisher_t * pub);
ReturnCode_t hmw_publisher_wait_for_acknowledgments(
    hmw_publisher_t * pub,
    Duration_t max_wait);
hmw_domain_participant_t * hmw_publisher_get_participant(hmw_publisher_t * pub);
ReturnCode_t hmw_publisher_set_default_datawriter_qos(
    hmw_publisher_t * pub,
    DataWriterQos qos);
ReturnCode_t hmw_publisher_get_default_datawriter_qos(
    hmw_publisher_t * pub,
    DataWriterQos * qos);
ReturnCode_t hmw_publisher_copy_from_topic_qos(
    hmw_publisher_t * pub,
    DataWriterQos * writer_qos,
    TopicQos a_topic_qos);

struct hmw_datawriter_s
{
    void * handle_ = NULL;
} hmw_datawriter_t;

ReturnCode_t hmw_datawriter_enable(hmw_datawriter_t * writer);
StatusCondition hmw_datawriter_get_statuscondition(hmw_datawriter_t * writer);
StatusMask hmw_datawriter_get_status_changes(hmw_datawriter_t * writer);
InstanceHandle_t hmw_datawriter_get_instance_handle(hmw_datawriter_t * writer);
InstanceHandle_t hmw_datawriter_register_instance(
    hmw_datawriter_t * writer,
    Data instance_data);
InstanceHandle_t hmw_datawriter_register_instance_w_timestamp(
    hmw_datawriter_t * writer,
    Data instance_data,
    Time_t * source_timestamp);
ReturnCode_t hmw_datawriter_hmw_datawriter_unregister_instance(
    hmw_datawriter_t * writer,
    Data instance_data,
    InstanceHandle_t handle);
ReturnCode_t hmw_datawriter_unregister_instance_w_timestamp(
    hmw_datawriter_t * writer,
    Data instance_data,
    InstanceHandle_t handle,
    Time_t * source_timestamp);
ReturnCode_t hmw_datawriter_write(
    hmw_datawriter_t * writer,
    Data instance_data,
    InstanceHandle_t handle);
ReturnCode_t hmw_datawriter_write_w_timestamp(
    hmw_datawriter_t * writer,
    Data instance_data,
    InstanceHandle_t handle,
    Time_t * source_timestamp);
ReturnCode_t hmw_datawriter_dispose(
    hmw_datawriter_t * writer,
    Data instance_data,
    InstanceHandle_t instance_handle);
ReturnCode_t hmw_datawriter_dispose_w_timestamp(
    hmw_datawriter_t * writer,
    Data instance_data,
    InstanceHandle_t instance_handle,
    Time_t * source_timestamp);
ReturnCode_t hmw_datawriter_get_key_value(
    hmw_datawriter_t * writer,
    Data key_holder,
    InstanceHandle_t handle);
InstanceHandle_t hmw_datawriter_lookup_instance(
    hmw_datawriter_t * writer,
    Data instance_data);
ReturnCode_t hmw_datawriter_set_qos(
    hmw_datawriter_t * writer,
    DataWriterQos qos);
ReturnCode_t hmw_datawriter_get_qos(
    hmw_datawriter_t * writer,
    DataWriterQos * qos);
ReturnCode_t hmw_datawriter_set_listener(
    hmw_datawriter_t * writer,
    hmw_datawriter_listener_t * listener,
    StatusMask mask);
hmw_datawriter_listener_t * hmw_datawriter_get_listener(hmw_datawriter_t * writer);
hmw_topic_t * hmw_datawriter_get_topic(hmw_datawriter_t * writer);
hmw_publisher_t hmw_datawriter_get_publisher(hmw_datawriter_t * writer);
ReturnCode_t hmw_datawriter_wait_for_acknowledgments(
    hmw_datawriter_t * writer,
    Duration_t * max_wait);
// Access the status
ReturnCode_t hmw_datawriter_get_liveliness_lost_status(
    hmw_datawriter_t * writer,
    LivelinessLostStatus * status);
ReturnCode_t hmw_datawriter_get_offered_deadline_missed_status(
    hmw_datawriter_t * writer,
    OfferedDeadlineMissedStatus * status);
ReturnCode_t hmw_datawriter_get_offered_incompatible_qos_status(
    hmw_datawriter_t * writer,
    OfferedIncompatibleQosStatus * status);
ReturnCode_t hmw_datawriter_get_publication_matched_status(
    hmw_datawriter_t * writer,
    PublicationMatchedStatus * status);
ReturnCode_t hmw_datawriter_get_matched_subscriptions(
    hmw_datawriter_t * writer,
    InstanceHandleSeq * subscription_handles);
ReturnCode_t hmw_datawriter_get_matched_subscription_data(
    hmw_datawriter_t * writer,
    SubscriptionBuiltinTopicData * subscription_data,
    InstanceHandle_t subscription_handle);
ReturnCode_t hmw_datawriter_assert_liveliness(hmw_datawriter_t * writer);


typedef struct hmw_subscriber_s {
    void * handle_ = NULL;
} hmw_subscriber_t;

ReturnCode_t hmw_subscriber_enable(hmw_subscriber_t * sub);
StatusCondition hmw_subscriber_get_statuscondition(hmw_subscriber_t * sub);
StatusMask hmw_subscriber_get_status_changes(hmw_subscriber_t * sub);
InstanceHandle_t hmw_subscriber_get_instance_handle(hmw_subscriber_t * sub);
hmw_datareader_t * hmw_subscriber_create_datareader(
    hmw_subscriber_t * sub,
    hmw_topic_description_t * topic,
    DataReaderQos * qos,
    hmw_datareader_listener_t * listener,
    StatusMask mask);
ReturnCode_t hmw_subscriber_delete_datareader(
    hmw_subscriber_t * sub,
    hmw_datareader_t * datareader);
ReturnCode_t hmw_subscriber_delete_contained_entities(hmw_subscriber_t * sub);
hmw_datareader_t * hmw_subscriber_lookup_datareader(
    hmw_subscriber_t * sub,
    STRING topic_name); // TODO
ReturnCode_t hmw_subscriber_get_datareaders(
    hmw_subscriber_t * sub,
    DataReaderSeq readers,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
ReturnCode_t hmw_subscriber_notify_datareaders(hmw_subscriber_t * sub);
ReturnCode_t hmw_subscriber_set_qos(
    hmw_subscriber_t * sub,
    SubscriberQos * qos);
ReturnCode_t hmw_subscriber_get_qos(
    hmw_subscriber_t * sub,
    SubscriberQos * qos);
ReturnCode_t hmw_subscriber_set_listener(
    hmw_subscriber_t * sub,
    hmw_subscriber_listener_t * listener,
    StatusMask mask);
hmw_subscriber_listener_t * hmw_subscriber_get_listener(hmw_subscriber_t * sub);
ReturnCode_t hmw_subscriber_begin_access(hmw_subscriber_t * sub);
ReturnCode_t hmw_subscriber_end_access(hmw_subscriber_t * sub);
hmw_domain_participant_t * hmw_subscriber_get_participant(hmw_subscriber_t * sub);
ReturnCode_t hmw_subscriber_set_default_datareader_qos(
    hmw_subscriber_t * sub,
    DataReaderQos * qos);
ReturnCode_t hmw_subscriber_get_default_datareader_qos(
    hmw_subscriber_t * sub,
    DataReaderQos * qos);
ReturnCode_t hmw_subscriber_copy_from_topic_qos(
    hmw_subscriber_t * sub,
    DataReaderQos * datareader_qos,
    TopicQos * topic_qos);

typedef struct hmw_datareader {
    void * handle_ = NULL;
};

ReturnCode_t hmw_datareader_enable(hmw_datareader_t * reader);
StatusCondition hmw_datareader_get_statuscondition(hmw_datareader_t * reader);
StatusMask hmw_datareader_get_status_changes(hmw_datareader_t * reader);
InstanceHandle_t hmw_datareader_get_instance_handle(hmw_datareader_t * reader);
ReturnCode_t hmw_datareader_read(
    hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos,
    long max_samples,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
ReturnCode_t hmw_datareader_take(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos,
    long max_samples,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
ReturnCode_t hmw_datareader_read_w_condition(
    hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos,
    long max_samples,
    ReadCondition a_condition);
ReturnCode_t hmw_datareader_take_w_condition(
    hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos,
    long max_samples,
    ReadCondition a_condition);
ReturnCode_t hmw_datareader_read_next_sample(
    hmw_datareader_t * reader,
    Data data_values,
    SampleInfo sample_info);
ReturnCode_t hmw_datareader_take_next_sample(
    hmw_datareader_t * reader,
    Data data_values,
    SampleInfo sample_info);
ReturnCode_t hmw_datareader_read_instance(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos,
    long max_samples,
    InstanceHandle_t a_handle,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
ReturnCode_t hmw_datareader_take_instance(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos,
    long max_samples,
    InstanceHandle_t a_handle,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
ReturnCode_t hmw_datareader_read_next_instance(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos,
    long max_samples,
    InstanceHandle_t previous_handle,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
ReturnCode_t hmw_datareader_take_next_instance(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos,
    long max_samples,
    InstanceHandle_t previous_handle,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
ReturnCode_t hmw_datareader_read_next_instance_w_condition(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos,
    long max_samples,
    InstanceHandle_t previous_handle,
    ReadCondition a_condition);
ReturnCode_t hmw_datareader_take_next_instance_w_condition(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos,
    long max_samples,
    InstanceHandle_t previous_handle,
    ReadCondition a_condition);
ReturnCode_t hmw_datareader_return_loan(hmw_datareader_t * reader,
    DataSeq datas,
    SampleInfoSeq sample_infos);
ReturnCode_t hmw_datareader_get_key_value(hmw_datareader_t * reader,
    Data key_holder,
    InstanceHandle_t handle);
instanceHandle_t hmw_datareader_lookup_instance(hmw_datareader_t * reader,
    Data instance_data);
ReadCondition hmw_datareader_create_readcondition(hmw_datareader_t * reader,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states);
QueryCondition hmw_datareader_create_querycondition(hmw_datareader_t * reader,
    SampleStateMask sample_states,
    ViewStateMask view_states,
    InstanceStateMask instance_states,
    string query_expression,
    StringSeq query_parameters);
ReturnCode_t hmw_datareader_delete_readcondition(hmw_datareader_t * reader,
    ReadCondition a_condition);
ReturnCode_t hmw_datareader_delete_contained_entities(hmw_datareader_t * reader);
ReturnCode_t hmw_datareader_set_qos(
    hmw_datareader_t * reader,
    DataReaderQos qos);
ReturnCode_t hmw_datareader_get_qos(
    hmw_datareader_t * reader,
    DataReaderQos qos);
ReturnCode_t hmw_datareader_set_listener(
    hmw_datareader_t * reader,
    hmw_datareader_listener_t * listener,
    StatusMask mask);
hmw_datareader_listener_t * hmw_datareader_get_listener(hmw_datareader_t * reader);
hmw_topic_description_t * hmw_datareader_get_topicdescription(hmw_datareader_t * reader);
hmw_subscriber_t * hmw_datareader_get_subscriber(hmw_datareader_t * reader);
ReturnCode_t hmw_datareader_get_sample_rejected_status(
    hmw_datareader_t * reader,
    SampleRejectedStatus status);
ReturnCode_t hmw_datareader_get_liveliness_changed_status(
    hmw_datareader_t * reader,
    LivelinessChangedStatus status);
ReturnCode_t hmw_datareader_get_requested_deadline_missed_status(
    hmw_datareader_t * reader,
    RequestedDeadlineMissedStatus status);
ReturnCode_t hmw_datareader_get_requested_incompatible_qos_status(
    hmw_datareader_t * reader,
    RequestedIncompatibleQosStatus status);
ReturnCode_t hmw_datareader_get_subscription_matched_status(
    hmw_datareader_t * reader,
    SubscriptionMatchedStatus status);
ReturnCode_t hmw_datareader_get_sample_lost_status(
    hmw_datareader_t * reader,
    SampleLostStatus status);
ReturnCode_t hmw_datareader_wait_for_historical_data(
    hmw_datareader_t * reader,
    Duration_t * max_wait);
ReturnCode_t hmw_datareader_get_matched_publications(
    hmw_datareader_t * reader,
    InstanceHandleSeq publication_handles);
ReturnCode_t hmw_datareader_get_matched_publication_data(
    hmw_datareader_t * reader,
    PublicationBuiltinTopicData * publication_data,
    InstanceHandle_t publication_handle);

#ifdef __cplusplus
}
#endif

#endif // __HMW_ENTITIES_TYPE__