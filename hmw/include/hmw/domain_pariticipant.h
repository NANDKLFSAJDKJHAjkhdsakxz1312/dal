#ifndef HMW_DOMAIN_PARTICIPANT_H_
#define HMW_DOMAIN_PARTICIPANT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "rmw/return_type.h"
#include "rmw/base_type.h"
#include "rmw/status.h"
#include "rmw/topic.h"
#include "rmw/publisher.h"
#include "rmw/subscriber.h"

typedef SEQUENCE(InstanceHandle_t, 1024) InstanceHandleSeq;

typedef struct hmw_domain_participant_s
{
    void * handle_ = NULL;
} hmw_domain_participant_t;

typedef struct hmw_domain_participant_listener_s
{
    void * handle_ = NULL;
    void (* on_inconsistent_topic)(hmw_topic_t *,
        InconsistentTopicStatus *) = NULL;
    void (* on_liveliness_lost)(hmw_datawriter_t *,
        LivelinessLostStatus *) = NULL;
    void (* on_offered_deadline_missed)(hmw_datawriter_t *,
        OfferedDeadlineMissedStatus *) = NULL;
    void (* on_offered_incompatible_qos)(hmw_datawriter_t *,
        OfferedIncompatibleQosStatus *) = NULL;
    void (* on_data_on_readers)(hmw_subscriber_t *) = NULL;
    void (* on_sample_lost)(hmw_datareader_t *,
        SampleLostStatus *) = NULL;
    void (* on_data_available)(hmw_datareader_t *) = NULL;
    void (* on_sample_rejected)(hmw_datareader_t *,
        SampleRejectedStatus *) = NULL;
    void (* on_liveliness_changed)(hmw_datareader_t *,
        LivelinessChangedStatus *) = NULL;
    void (* on_requested_deadline_missed)(hmw_datareader_t *,
        RequestedDeadlineMissedStatus *) = NULL;
    void (* on_requested_incompatible_qos)(hmw_datareader_t *,
        RequestedIncompatibleQosStatus *) = NULL;
    void (* on_publication_matched)(hmw_datawriter_t *,
        PublicationMatchedStatus *) = NULL;
    void (* on_subscription_matched)(hmw_datareader_t *,
        SubscriptionMatchedStatus *) = NULL;
} hmw_domain_participant_listener_t;

ReturnCode_t hmw_domain_participant_enable(hmw_domain_participant_t * entity);
StatusCondition hmw_domain_participant_get_statuscondition(hmw_domain_participant_t * entity);
StatusMask hmw_domain_participant_get_status_changes(hmw_domain_participant_t * entity);
InstanceHandle_t hmw_domain_participant_get_instance_handle(hmw_domain_participant_t * entity);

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
    Duration_t * timeout);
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

#ifdef __cplusplus
}
#endif

#endif  // HMW_DOMAIN_PARTICIPANT_H_
