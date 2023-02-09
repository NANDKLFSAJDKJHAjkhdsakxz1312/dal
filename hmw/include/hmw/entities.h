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

// struct Entity
// {
//     // ReturnCode_t set_qos(
//     // in EntityQos qos);
//     // ReturnCode_t get_qos(
//     // inout EntityQos qos);
//     // ReturnCode_t set_listener(
//     // in Listener l,
//     // in StatusMask mask);
//     // Listener get_listener();
//     void* handle = NULL;
// };
// ReturnCode_t Entity_enable(Entity* entity);
// StatusCondition Entity_get_statuscondition(Entity* entity);
// StatusMask Entity_get_status_changes(Entity* entity);
// InstanceHandle_t Entity_get_instance_handle(Entity* entity);

struct DomainParticipant
{
    void * handle_ = NULL;
};
ReturnCode_t DomainParticipant_enable(Entity* entity);
StatusCondition DomainParticipant_get_statuscondition(Entity* entity);
StatusMask DomainParticipant_get_status_changes(Entity* entity);
InstanceHandle_t DomainParticipant_get_instance_handle(Entity* entity);
// Factory interfaces
Publisher DomainParticipant_create_publisher(DomainParticipant* part, PublisherQos qos, PublisherListener a_listener, StatusMask mask);
ReturnCode_t DomainParticipant_delete_publisher(DomainParticipant* part, Publisher p);
Subscriber DomainParticipant_create_subscriber(DomainParticipant* part, SubscriberQos qos, SubscriberListener a_listener, StatusMask mask);
ReturnCode_t DomainParticipant_delete_subscriber(DomainParticipant* part, Subscriber s);

Subscriber DomainParticipant_get_builtin_subscriber(DomainParticipant* part);

Topic DomainParticipant_create_topic(STRING topic_name, STRING type_name, TopicQos qos, TopicListener a_listener, StatusMask mask);
ReturnCode_t DomainParticipant_delete_topic(DomainParticipant* part, Topic a_topic);
Topic DomainParticipant_find_topic(DomainParticipant* part, STRING topic_name, Duration_t timeout);
TopicDescription DomainParticipant_lookup_topicdescription(DomainParticipant* part, STRING name);

ContentFilteredTopic DomainParticipant_create_contentfilteredtopic(DomainParticipant* part, STRING name, Topic related_topic, 
    STRING filter_expression, SEQUENCE(STRING, 255) expression_parameters);
ReturnCode_t DomainParticipant_delete_contentfilteredtopic(DomainParticipant* part, ContentFilteredTopic a_contentfilteredtopic);

MultiTopic DomainParticipant_create_multitopic(DomainParticipant* part, STRING name, STRING type_name, 
    STRING subscription_expression, SEQUENCE(STRING, 255) expression_parameters);
ReturnCode_t DomainParticipant_delete_multitopic(DomainParticipant* part, MultiTopic a_multitopic);

ReturnCode_t DomainParticipant_delete_contained_entities(DomainParticipant* part);

ReturnCode_t DomainParticipant_set_qos(DomainParticipant* part, DomainParticipantQos qos);
ReturnCode_t DomainParticipant_get_qos(DomainParticipantQos* qos);

ReturnCode_t DomainParticipant_set_listener(DomainParticipant* part, DomainParticipantListener a_listener, StatusMask mask);
DomainParticipantListener DomainParticipant_get_listener(DomainParticipant* part);

ReturnCode_t DomainParticipant_ignore_participant(DomainParticipant* part, InstanceHandle_t handle);
ReturnCode_t DomainParticipant_ignore_topic(DomainParticipant* part, InstanceHandle_t handle);
ReturnCode_t DomainParticipant_ignore_publication(DomainParticipant* part, InstanceHandle_t handle);
ReturnCode_t DomainParticipant_ignore_subscription(DomainParticipant* part, InstanceHandle_t handle);

DomainId_t DomainParticipant_get_domain_id(DomainParticipant* part);

ReturnCode_t DomainParticipant_assert_liveliness(DomainParticipant* part);

ReturnCode_t DomainParticipant_set_default_publisher_qos(DomainParticipant* part, PublisherQos qos);
ReturnCode_t DomainParticipant_get_default_publisher_qos(DomainParticipant* part, PublisherQos* qos);
ReturnCode_t DomainParticipant_set_default_subscriber_qos(DomainParticipant* part, SubscriberQos qos);
ReturnCode_t DomainParticipant_get_default_subscriber_qos(DomainParticipant* part, SubscriberQos* qos);
ReturnCode_t DomainParticipant_set_default_topic_qos(DomainParticipant* part, TopicQos qos);
ReturnCode_t DomainParticipant_get_default_topic_qos(DomainParticipant* part, TopicQos* qos);

ReturnCode_t DomainParticipant_get_discovered_participants(DomainParticipant* part, InstanceHandleSeq* participant_handles);
ReturnCode_t DomainParticipant_get_discovered_participant_data(DomainParticipant* part, ParticipantBuiltinTopicData* participant_data,
    InstanceHandle_t participant_handle);
ReturnCode_t DomainParticipant_get_discovered_topics(DomainParticipant* part, InstanceHandleSeq topic_handles);
ReturnCode_t DomainParticipant_get_discovered_topic_data(DomainParticipant* part, TopicBuiltinTopicData* topic_data, InstanceHandle_t* topic_handle);

boolean DomainParticipant_contains_entity(DomainParticipant* part, InstanceHandle_t a_handle);
ReturnCode_t DomainParticipant_get_current_time(DomainParticipant* part, Time_t* current_time);

struct DomainParticipantFactory
{
    void* handle_ = NULL;
};

DomainParticipant DPFactory_create_participant(DomainId_t domain_id, DomainParticipantQos qos, DomainParticipantListener a_listener, StatusMask mask);
ReturnCode_t DPFactory_delete_participant(DomainParticipant a_participant);
DomainParticipant DPFactory_lookup_participant(DomainId_t domain_id);

ReturnCode_t DPFactory_set_default_participant_qos(DomainParticipantQos qos);
ReturnCode_t DPFactory_get_default_participant_qos(DomainParticipantQos* qos);
ReturnCode_t DPFactory_set_qos(DomainParticipantFactoryQos qos);
ReturnCode_t DPFactory_get_qos(DomainParticipantFactoryQos* qos);

struct TypeSupport
{
    void * handle_;
};
ReturnCode_t TypeSupport_register_type(DomainParticipant domain, STRING type_name);
STRING TypeSupport_get_type_name();

struct TopicDescription
{
    STRING type_name;
    STRING name;
    DomainParticipant participant;
};

struct Topic
{
    struct TopiTopic_cDescription desc;
};
ReturnCode_t Topic_enable(Entity* entity);
StatusCondition Topic_get_statuscondition(Entity* entity);
StatusMask Topic_get_status_changes(Entity* entity);
InstanceHandle_t Topic_get_instance_handle(Entity* entity);
ReturnCode_t Topic_set_qos(Topic* topic, TopicQos qos);
ReturnCode_t Topic_get_qos(Topic* topic, TopicQos* qos);
ReturnCode_t Topic_set_listener(Topic* topic, TopicListener a_listener, StatusMask mask);
TopicListener Topic_get_listener(Topic* topic);
// Access the status
ReturnCode_t Topic_get_inconsistent_topic_status(Topic* topic, InconsistentTopicStatus* a_status);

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
struct Publisher
{
    void * handle = NULL;
};
ReturnCode_t Publisher_enable(Publisher* pub);
StatusCondition Publisher_get_statuscondition(Publisher* pub);
StatusMask Publisher_get_status_changes(Publisher* pub);
InstanceHandle_t Publisher_get_instance_handle(Publisher* pub);
DataWriter Publisher_create_datawriter(Publisher* pub, Topic a_topic, 
    DataWriterQos qos, DataWriterListener a_listener, StatusMask mask);
ReturnCode_t Publisher_delete_datawriter(Publisher* pub, DataWriter a_datawriter);
DataWriter Publisher_lookup_datawriter(Publisher* pub, STRING topic_name);

ReturnCode_t Publisher_delete_contained_entities(Publisher* pub);

ReturnCode_t Publisher_set_qos(Publisher* pub, PublisherQos qos);
ReturnCode_t Publisher_get_qos(Publisher* pub, PublisherQos* qos);

ReturnCode_t Publisher_set_listener(Publisher* pub, PublisherListener a_listener,
    StatusMask mask);
PublisherListener Publisher_get_listener(Publisher* pub);

ReturnCode_t Publisher_suspend_publications(Publisher pubv);
ReturnCode_t Publisher_resume_publications(Publisher* pub);
ReturnCode_t Publisher_begin_coherent_changes(Publisher* pub);
ReturnCode_t Publisher_end_coherent_changes(Publisher* pub);
ReturnCode_t Publisher_wait_for_acknowledgments(Publisher* pub, Duration_t max_wait);
DomainParticipant Publisher_get_participant(Publisher* pub);
ReturnCode_t Publisher_set_default_datawriter_qos(Publisher* pub, DataWriterQos qos);
ReturnCode_t Publisher_get_default_datawriter_qos(Publisher* pub, DataWriterQos* qos);
ReturnCode_t Publisher_copy_from_topic_qos(Publisher* pub, DataWriterQos* a_datawriter_qos,
    TopicQos a_topic_qos);

struct DataWriter
{
    void* handle_ = NULL;
};
ReturnCode_t DataWriter_enable(DataWriter* writer);
StatusCondition DataWriter_get_statuscondition(DataWriter* writer);
StatusMask DataWriter_get_status_changes(DataWriter* writer);
InstanceHandle_t DataWriter_get_instance_handle(DataWriter* writer);
// InstanceHandle_t register_instance(
// in Data instance_data);
// InstanceHandle_t register_instance_w_timestamp(
// in Data instance_data,
// in Time_t source_timestamp);
// ReturnCode_t unregister_instance(
// in Data instance_data,
// in InstanceHandle_t handle);
// ReturnCode_t unregister_instance_w_timestamp(
// in Data instance_data,
// in InstanceHandle_t handle,
// in Time_t source_timestamp);
ReturnCode_t DataWriter_write(DataWriter* writer, void* instance_data, InstanceHandle_t handle);
// ReturnCode_t write_w_timestamp(
// in Data instance_data,
// in InstanceHandle_t handle,
// in Time_t source_timestamp);
// ReturnCode_t dispose(
// in Data instance_data,
// in InstanceHandle_t instance_handle);
// ReturnCode_t dispose_w_timestamp(
// in Data instance_data,
// in InstanceHandle_t instance_handle,
// in Time_t source_timestamp);
// ReturnCode_t get_key_value(
// inout Data key_holder,
// in InstanceHandle_t handle);
// InstanceHandle_t lookup_instance(
// in Data instance_data);
ReturnCode_t DataWriter_set_qos(DataWriter* writer, DataWriterQos qos);
ReturnCode_t DataWriter_get_qos(DataWriter* writer, DataWriterQos* qos);

ReturnCode_t DataWriter_set_listener(DataWriter* writer, DataWriterListener a_listener,
    StatusMask mask);
DataWriterListener DataWriter_get_listener(DataWriter* writer);

Topic DataWriter_get_topic(DataWriter* writer);

Publisher DataWriter_get_publisher(DataWriter* writer);

ReturnCode_t DataWriter_wait_for_acknowledgments(DataWriter* writer, 
    Duration_t max_wait);
// Access the status
ReturnCode_t DataWriter_get_liveliness_lost_status(DataWriter* writer, 
    LivelinessLostStatus* status);
ReturnCode_t DataWriter_get_offered_deadline_missed_status(DataWriter* writer, OfferedDeadlineMissedStatus* status);
ReturnCode_t DataWriter_get_offered_incompatible_qos_status(DataWriter* writer, OfferedIncompatibleQosStatus* status);
ReturnCode_t DataWriter_get_publication_matched_status(DataWriter* writer, PublicationMatchedStatus* status);
ReturnCode_t DataWriter_assert_liveliness(DataWriter* writer);
ReturnCode_t DataWriter_get_matched_subscriptions(DataWriter* writer, InstanceHandleSeq* subscription_handles);
ReturnCode_t DataWriter_get_matched_subscription_data(DataWriter* writer, SubscriptionBuiltinTopicData* subscription_data,
    InstanceHandle_t subscription_handle);


typedef struct Subscriber {
    void * handle_ = NULL;
};
ReturnCode_t Subscriber_enable(Subscriber* sub);
StatusCondition Subscriber_get_statuscondition(Subscriber* sub);
StatusMask Subscriber_get_status_changes(Subscriber* sub);
InstanceHandle_t Subscriber_get_instance_handle(Subscriber* sub);
DataReader * Subscriber_create_datareader(Subscriber * sub, TopicDescription * topic, DataReaderQos * qos, DataReaderListener * listener, StatusMask mask);
ReturnCode_t Subscriber_delete_datareader(Subscriber * sub, DataReader * datareader);
ReturnCode_t Subscriber_delete_contained_entities(Subscriber * sub);
DataReader * Subscriber_lookup_datareader(Subscriber * sub, STRING topic_name); // TODO
ReturnCode_t Subscriber_get_datareaders(Subscriber * sub, DataReaderSeq readers, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t Subscriber_notify_datareaders(Subscriber * sub);
ReturnCode_t Subscriber_set_qos(Subscriber * sub, SubscriberQos * qos);
ReturnCode_t Subscriber_get_qos(Subscriber * sub, SubscriberQos * qos);
ReturnCode_t Subscriber_set_listener(Subscriber * sub, SubscriberListener * listener, StatusMask mask);
SubscriberListener * Subscriber_get_listener(Subscriber * sub);
ReturnCode_t Subscriber_begin_access(Subscriber * sub);
ReturnCode_t Subscriber_end_access(Subscriber * sub);
DomainParticipant * Subscriber_get_participant(Subscriber * sub);
ReturnCode_t Subscriber_set_default_datareader_qos(Subscriber * sub, DataReaderQos * qos);
ReturnCode_t Subscriber_get_default_datareader_qos(Subscriber * sub, DataReaderQos * qos);
ReturnCode_t Subscriber_copy_from_topic_qos(Subscriber * sub, DataReaderQos * datareader_qos, TopicQos * topic_qos);

typedef struct DataReader {
    void * handle_ = NULL;
};
ReturnCode_t DataReader_enable(DataReader* reader);
StatusCondition DataReader_get_statuscondition(DataReader* reader);
StatusMask DataReader_get_status_changes(DataReader* reader);
InstanceHandle_t DataReader_get_instance_handle(DataReader* reader);
ReturnCode_t DataReader_read(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t DataReader_take(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t DataReader_read_w_condition(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, ReadCondition a_condition);
ReturnCode_t DataReader_take_w_condition(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, ReadCondition a_condition);
ReturnCode_t DataReader_read_next_sample(DataReader * reader, Data data_values, SampleInfo sample_info);
ReturnCode_t DataReader_take_next_sample(DataReader * reader, Data data_values, SampleInfo sample_info);
ReturnCode_t DataReader_read_instance(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t a_handle, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t DataReader_take_instance(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t a_handle, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t DataReader_read_next_instance(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t previous_handle, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t DataReader_take_next_instance(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t previous_handle, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t DataReader_read_next_instance_w_condition(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t previous_handle, ReadCondition a_condition);
ReturnCode_t DataReader_take_next_instance_w_condition(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t previous_handle, ReadCondition a_condition);
ReturnCode_t DataReader_return_loan(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos);
ReturnCode_t DataReader_get_key_value(DataReader * reader, Data key_holder, InstanceHandle_t handle);
instanceHandle_t DataReader_lookup_instance(DataReader * reader, Data instance_data);
ReadCondition DataReader_create_readcondition(DataReader * reader, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
QueryCondition DataReader_create_querycondition(DataReader * reader, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states, string query_expression, StringSeq query_parameters);
ReturnCode_t DataReader_delete_readcondition(DataReader * reader, ReadCondition a_condition);
ReturnCode_t DataReader_delete_contained_entities(DataReader * reader);
ReturnCode_t DataReader_set_qos(DataReader * reader, DataReaderQos qos);
ReturnCode_t DataReader_get_qos(DataReader * reader, DataReaderQos qos);
ReturnCode_t DataReader_set_listener(DataReader * reader, DataReaderListener a_listener, StatusMask mask);
DataReaderListener DataReader_get_listener(DataReader * reader);
TopicDescription DataReader_get_topicdescription(DataReader * reader);
Subscriber DataReader_get_subscriber(DataReader * reader);
ReturnCode_t DataReader_get_sample_rejected_status(DataReader * reader, SampleRejectedStatus status);
ReturnCode_t DataReader_get_liveliness_changed_status(DataReader * reader, LivelinessChangedStatus status);
ReturnCode_t DataReader_get_requested_deadline_missed_status(DataReader * reader, RequestedDeadlineMissedStatus status);
ReturnCode_t DataReader_get_requested_incompatible_qos_status(DataReader * reader, RequestedIncompatibleQosStatus status);
ReturnCode_t DataReader_get_subscription_matched_status(DataReader * reader, SubscriptionMatchedStatus status);
ReturnCode_t DataReader_get_sample_lost_status(DataReader * reader, SampleLostStatus status);
ReturnCode_t DataReader_wait_for_historical_data(DataReader * reader, Duration_t max_wait);
ReturnCode_t DataReader_get_matched_publications(DataReader * reader, InstanceHandleSeq publication_handles);
ReturnCode_t DataReader_get_matched_publication_data(DataReader * reader, PublicationBuiltinTopicData publication_data, InstanceHandle_t publication_handle);


#ifdef __cplusplus
}
#endif

#endif // __HMW_ENTITIES_TYPE__