#ifndef __HMW_ENTITIES_TYPE__
#define __HMW_ENTITIES_TYPE__

#include "base_type.h"

#ifdef __cplusplus
extern "C"
{
#endif
typedef SEQUENCE(InstanceHandle_t, 1024) InstanceHandleSeq;

struct Entity
{
    // ReturnCode_t set_qos(
    // in EntityQos qos);
    // ReturnCode_t get_qos(
    // inout EntityQos qos);
    // ReturnCode_t set_listener(
    // in Listener l,
    // in StatusMask mask);
    // Listener get_listener();
    void* handle = NULL;
};
ReturnCode_t Entity_enable(Entity Entity);
StatusCondition Entity_get_statuscondition(Entity Entity);
StatusMask Entity_get_status_changes(Entity Entity);
InstanceHandle_t Entity_get_instance_handle(Entity Entity);

struct DomainParticipant
{
    void * handle_ = NULL;
};
// Factory interfaces
Publisher create_publisher(DomainParticipant part, PublisherQos qos, PublisherListener a_listener, StatusMask mask);
ReturnCode_t delete_publisher(DomainParticipant part, Publisher p);
Subscriber create_subscriber(DomainParticipant part, SubscriberQos qos, SubscriberListener a_listener, StatusMask mask);
ReturnCode_t delete_subscriber(DomainParticipant part, Subscriber s);

Subscriber get_builtin_subscriber(DomainParticipant part);

Topic create_topic(STRING topic_name, STRING type_name, TopicQos qos, TopicListener a_listener, StatusMask mask);
ReturnCode_t delete_topic(DomainParticipant part, Topic a_topic);
Topic find_topic(DomainParticipant part, STRING topic_name, Duration_t timeout);
TopicDescription lookup_topicdescription(DomainParticipant part, STRING name);

ContentFilteredTopic create_contentfilteredtopic(DomainParticipant part, STRING name, Topic related_topic, 
    STRING filter_expression, SEQUENCE(STRING, 255) expression_parameters);
ReturnCode_t delete_contentfilteredtopic(DomainParticipant part, ContentFilteredTopic a_contentfilteredtopic);

MultiTopic create_multitopic(DomainParticipant part, STRING name, STRING type_name, 
    STRING subscription_expression, SEQUENCE(STRING, 255) expression_parameters);
ReturnCode_t delete_multitopic(DomainParticipant part, MultiTopic a_multitopic);

ReturnCode_t delete_contained_entities(DomainParticipant part);

ReturnCode_t set_qos(DomainParticipant part, DomainParticipantQos qos);
ReturnCode_t get_qos(DomainParticipantQos* qos);

ReturnCode_t set_listener(DomainParticipant part, DomainParticipantListener a_listener, StatusMask mask);
DomainParticipantListener get_listener(DomainParticipant part);

ReturnCode_t ignore_participant(DomainParticipant part, InstanceHandle_t handle);
ReturnCode_t ignore_topic(DomainParticipant part, InstanceHandle_t handle);
ReturnCode_t ignore_publication(DomainParticipant part, InstanceHandle_t handle);
ReturnCode_t ignore_subscription(DomainParticipant part, InstanceHandle_t handle);

DomainId_t get_domain_id(DomainParticipant part);

ReturnCode_t assert_liveliness(DomainParticipant part);

ReturnCode_t set_default_publisher_qos(DomainParticipant part, PublisherQos qos);
ReturnCode_t get_default_publisher_qos(DomainParticipant part, PublisherQos* qos);
ReturnCode_t set_default_subscriber_qos(DomainParticipant part, SubscriberQos qos);
ReturnCode_t get_default_subscriber_qos(DomainParticipant part, SubscriberQos* qos);
ReturnCode_t set_default_topic_qos(DomainParticipant part, TopicQos qos);
ReturnCode_t get_default_topic_qos(DomainParticipant part, TopicQos* qos);

ReturnCode_t get_discovered_participants(DomainParticipant part, InstanceHandleSeq* participant_handles);
ReturnCode_t get_discovered_participant_data(DomainParticipant part, ParticipantBuiltinTopicData* participant_data,
    InstanceHandle_t participant_handle);
ReturnCode_t get_discovered_topics(DomainParticipant part, InstanceHandleSeq topic_handles);
ReturnCode_t get_discovered_topic_data(DomainParticipant part, TopicBuiltinTopicData* topic_data, InstanceHandle_t* topic_handle);

boolean contains_entity(DomainParticipant part, InstanceHandle_t a_handle);
ReturnCode_t get_current_time(Time_t* current_time);


interface DomainParticipantFactory
{
    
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

ReturnCode_t Topic_set_qos(Topic topic, TopicQos qos);
ReturnCode_t Topic_get_qos(Topic topic, TopicQos* qos);
ReturnCode_t Topic_set_listener(Topic topic, TopicListener a_listener, StatusMask mask);
TopicListener Topic_get_listener(Topic topic);
// Access the status
ReturnCode_t Topic_get_inconsistent_topic_status(Topic topic, InconsistentTopicStatus* a_status);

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
DataWriter Publisher_create_datawriter(Publisher pub, Topic a_topic, 
    DataWriterQos qos, DataWriterListener a_listener, StatusMask mask);
ReturnCode_t Publisher_delete_datawriter(Publisher pub, DataWriter a_datawriter);
DataWriter Publisher_lookup_datawriter(Publisher pub, STRING topic_name);

ReturnCode_t Publisher_delete_contained_entities(Publisher pub);

ReturnCode_t Publisher_set_qos(Publisher pub, PublisherQos qos);
ReturnCode_t Publisher_get_qos(Publisher pub, PublisherQos* qos);

ReturnCode_t Publisher_set_listener(Publisher pub, PublisherListener a_listener,
    StatusMask mask);
PublisherListener Publisher_get_listener(Publisher pub);

ReturnCode_t Publisher_suspend_publications(Publisher pubv);
ReturnCode_t Publisher_resume_publications(Publisher pub);
ReturnCode_t Publisher_begin_coherent_changes(Publisher pub);
ReturnCode_t Publisher_end_coherent_changes(Publisher pub);
ReturnCode_t Publisher_wait_for_acknowledgments(Publisher pub, Duration_t max_wait);
DomainParticipant Publisher_get_participant(Publisher pub);
ReturnCode_t Publisher_set_default_datawriter_qos(Publisher pub, DataWriterQos qos);
ReturnCode_t Publisher_get_default_datawriter_qos(Publisher pub, DataWriterQos* qos);
ReturnCode_t Publisher_copy_from_topic_qos(Publisher pub, DataWriterQos* a_datawriter_qos,
    TopicQos a_topic_qos);

struct DataWriter
{
    void* handle_ = NULL;
};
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
// ReturnCode_t write(
// in Data instance_data,
// in InstanceHandle_t handle);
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
ReturnCode_t DataWriter_set_qos(DataWriter writer, DataWriterQos qos);
ReturnCode_t DataWriter_get_qos(DataWriter writer, DataWriterQos* qos);

ReturnCode_t DataWriter_set_listener(DataWriter writer, DataWriterListener a_listener,
    StatusMask mask);
DataWriterListener DataWriter_get_listener(DataWriter writer);

Topic DataWriter_get_topic(DataWriter writer);

Publisher DataWriter_get_publisher(DataWriter writer);

ReturnCode_t DataWriter_wait_for_acknowledgments(DataWriter writer, 
    Duration_t max_wait);
// Access the status
ReturnCode_t DataWriter_get_liveliness_lost_status(DataWriter writer, 
    LivelinessLostStatus* status);
ReturnCode_t DataWriter_get_offered_deadline_missed_status(DataWriter writer, OfferedDeadlineMissedStatus* status);
ReturnCode_t DataWriter_get_offered_incompatible_qos_status(DataWriter writer, OfferedIncompatibleQosStatus* status);
ReturnCode_t DataWriter_get_publication_matched_status(DataWriter writer, PublicationMatchedStatus* status);
ReturnCode_t DataWriter_assert_liveliness(DataWriter writer);
ReturnCode_t DataWriter_get_matched_subscriptions(DataWriter writer, InstanceHandleSeq* subscription_handles);
ReturnCode_t DataWriter_get_matched_subscription_data(DataWriter writer, SubscriptionBuiltinTopicData* subscription_data,
    InstanceHandle_t subscription_handle);

#ifdef __cplusplus
}
#endif

#endif // __HMW_ENTITIES_TYPE__