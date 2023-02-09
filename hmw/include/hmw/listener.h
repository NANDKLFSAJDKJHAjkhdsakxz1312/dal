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
    void * data;
    void (* on_inconsistent_topic)(hmw_topic_t *,
        InconsistentTopicStatus *);
    void (* on_liveliness_lost)(hmw_datawriter_t *,
        LivelinessLostStatus *);
    void (* on_offered_deadline_missed)(hmw_datawriter_t *,
        OfferedDeadlineMissedStatus *);
    void (* on_offered_incompatible_qos)(hmw_datawriter_t *,
        OfferedIncompatibleQosStatus *);
    void (* on_data_on_readers)(hmw_subscriber_t *);
    void (* on_sample_lost)(hmw_datareader_t *,
        SampleLostStatus *);
    void (* on_data_available)(hmw_datareader_t *);
    void (* on_sample_rejected)(hmw_datareader_t *,
        SampleRejectedStatus *);
    void (* on_liveliness_changed)(hmw_datareader_t *,
        LivelinessChangedStatus *);
    void (* on_requested_deadline_missed)(hmw_datareader_t *,
        RequestedDeadlineMissedStatus *);
    void (* on_requested_incompatible_qos)(hmw_datareader_t *,
        RequestedIncompatibleQosStatus *);
    void (* on_publication_matched)(hmw_datawriter_t *,
        PublicationMatchedStatus *);
    void (* on_subscription_matched)(hmw_datareader_t *,
        SubscriptionMatchedStatus *);
} hmw_domain_participant_listener_t;

typedef struct hmw_topic_listener_s
{
    void * data;
    void (* on_inconsistent_topic)(hmw_topic_t *,
        InconsistentTopicStatus *);
} hmw_topic_listener_t;

typedef struct hmw_pub_listener_s
{
    void * data;
    void (* on_offered_deadline_missed)(hmw_datawriter_t *,
        OfferedDeadlineMissedStatus *);
    void (* on_offered_incompatible_qos)(hmw_datawriter_t *,
        OfferedIncompatibleQosStatus *);
    void (* on_liveliness_lost)(hmw_datawriter_t *,
        LivelinessLostStatus *);
    void (* on_publication_matched)(hmw_datawriter_t *,
        PublicationMatchedStatus *);
} hmw_pub_listener_t;

typedef struct hmw_datawriter_listener_s
{
    void * data;
    void (* on_offered_deadline_missed)(hmw_datawriter_t *,
        OfferedDeadlineMissedStatus *);
    void (* on_offered_incompatible_qos)(hmw_datawriter_t *,
        OfferedIncompatibleQosStatus *);
    void (* on_liveliness_lost)(hmw_datawriter_t *,
        LivelinessLostStatus *);
    void (* on_publication_matched)(hmw_datawriter_t *,
        PublicationMatchedStatus *);
} hmw_datawriter_listener_t;

typedef struct hmw_sub_listener_s
{
    void * data;
    void (* on_data_on_readers)(hmw_subscriber_t *);
    void (* on_requested_deadline_missed)(hmw_datareader_t *,
        RequestedDeadlineMissedStatus *);
    void (* on_requested_incompatible_qos)(hmw_datareader_t *,
        RequestedIncompatibleQosStatus *);
    void (* on_sample_rejected)(hmw_datareader_t *,
        SampleRejectedStatus *);
    void (* on_liveliness_changed)(hmw_datareader_t *,
        LivelinessChangedStatus *);
    void (* on_data_available)(hmw_datareader_t *);
    void (* on_subscription_matched)(hmw_datareader_t *,
        SubscriptionMatchedStatus *);
    void (* on_sample_lost)(hmw_datareader_t *,
        SampleLostStatus *);
} hmw_sub_listener_t;

typedef struct hmw_datareader_listener_s
{
    void * data;
    void (* on_requested_deadline_missed)(hmw_datareader_t *,
        RequestedDeadlineMissedStatus *);
    void (* on_requested_incompatible_qos)(hmw_datareader_t *,
        RequestedIncompatibleQosStatus *);
    void (* on_sample_rejected)(hmw_datareader_t *,
        SampleRejectedStatus *);
    void (* on_liveliness_changed)(hmw_datareader_t *,
        LivelinessChangedStatus *);
    void (* on_data_available)(hmw_datareader_t *);
    void (* on_subscription_matched)(hmw_datareader_t *,
        SubscriptionMatchedStatus *);
    void (* on_sample_lost)(hmw_datareader_t *,
        SampleLostStatus *);
} hmw_datareader_listener_t;

#ifdef __cplusplus
}
#endif

#endif  // H_LISTENER_H
