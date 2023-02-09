#ifndef HMW_PUBLISHER_H_
#define HMW_PUBLISHER_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "rmw/return_type.h"
#include "rmw/base_type.h"
#include "rmw/status.h"

typedef SEQUENCE(InstanceHandle_t, 1024) InstanceHandleSeq;

typedef struct hmw_publisher_s
{
    void * handle = NULL;
} hmw_publisher_t;

struct hmw_datawriter_s
{
    void * handle_ = NULL;
} hmw_datawriter_t;

typedef struct hmw_publisher_listener_s
{
    void * handle_ = NULL;
    void (* on_offered_deadline_missed)(hmw_datawriter_t *,
        OfferedDeadlineMissedStatus *) = NULL;
    void (* on_offered_incompatible_qos)(hmw_datawriter_t *,
        OfferedIncompatibleQosStatus *) = NULL;
    void (* on_liveliness_lost)(hmw_datawriter_t *,
        LivelinessLostStatus *) = NULL;
    void (* on_publication_matched)(hmw_datawriter_t *,
        PublicationMatchedStatus *) = NULL;
} hmw_publisher_listener_t;

typedef struct hmw_datawriter_listener_s
{
    void * handle_ = NULL;
    void (* on_offered_deadline_missed)(hmw_datawriter_t *,
        OfferedDeadlineMissedStatus *) = NULL;
    void (* on_offered_incompatible_qos)(hmw_datawriter_t *,
        OfferedIncompatibleQosStatus *) = NULL;
    void (* on_liveliness_lost)(hmw_datawriter_t *,
        LivelinessLostStatus *) = NULL;
    void (* on_publication_matched)(hmw_datawriter_t *,
        PublicationMatchedStatus *) = NULL;
} hmw_datawriter_listener_t;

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

#ifdef __cplusplus
}
#endif

#endif  // HMW_PUBLISHER_H_
