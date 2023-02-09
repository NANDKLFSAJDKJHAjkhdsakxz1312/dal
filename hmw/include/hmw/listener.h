#ifndef H_LISTENER_H
#define H_LISTENER_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "hmw/types.h"
#include "hmw/base_type.h"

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

typedef struct hmw_topic_listener_s
{
    void * handle_ = NULL;
    void (* on_inconsistent_topic)(hmw_topic_t *,
        InconsistentTopicStatus *) = NULL;
} hmw_topic_listener_t;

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

typedef struct hmw_subscriber_listener_s
{
    void * handle_ = NULL;
    void (* on_data_on_readers)(hmw_subscriber_t *) = NULL;
    void (* on_requested_deadline_missed)(hmw_datareader_t *,
        RequestedDeadlineMissedStatus *) = NULL;
    void (* on_requested_incompatible_qos)(hmw_datareader_t *,
        RequestedIncompatibleQosStatus *) = NULL;
    void (* on_sample_rejected)(hmw_datareader_t *,
        SampleRejectedStatus *) = NULL;
    void (* on_liveliness_changed)(hmw_datareader_t *,
        LivelinessChangedStatus *) = NULL;
    void (* on_data_available)(hmw_datareader_t *) = NULL;
    void (* on_subscription_matched)(hmw_datareader_t *,
        SubscriptionMatchedStatus *) = NULL;
    void (* on_sample_lost)(hmw_datareader_t *,
        SampleLostStatus *) = NULL;
} hmw_subscriber_listener_t;

typedef struct hmw_datareader_listener_s
{
    void * handle_ = NULL;
    void (* on_requested_deadline_missed)(hmw_datareader_t *,
        RequestedDeadlineMissedStatus *) = NULL;
    void (* on_requested_incompatible_qos)(hmw_datareader_t *,
        RequestedIncompatibleQosStatus *) = NULL;
    void (* on_sample_rejected)(hmw_datareader_t *,
        SampleRejectedStatus *) = NULL;
    void (* on_liveliness_changed)(hmw_datareader_t *,
        LivelinessChangedStatus *) = NULL;
    void (* on_data_available)(hmw_datareader_t *) = NULL;
    void (* on_subscription_matched)(hmw_datareader_t *,
        SubscriptionMatchedStatus *) = NULL;
    void (* on_sample_lost)(hmw_datareader_t *,
        SampleLostStatus *) = NULL;
} hmw_datareader_listener_t;

#ifdef __cplusplus
}
#endif

#endif  // H_LISTENER_H
