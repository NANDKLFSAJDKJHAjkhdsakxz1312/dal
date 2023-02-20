/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include <iostream>

#include "hmw/allocator.h"
#include "hmw/error_handling.h"
#include "hmw/domain_participant.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/domain/DomainParticipantListener.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/subscriber/SampleInfo.hpp>

using namespace eprosima::fastdds::dds;
using namespace eprosima::fastrtps::types;

// PARTICIPANT
static hmw_ret_t 
hmw_qos_to_fastdds_qos_participant(
    hmw_domain_participant_qos_t * hqos,
    DomainParticipantQos * fqos)
{
    if (hqos == HMW_PARTICIPANT_QOS_DEFAULT) {
        (*fqos) = PARTICIPANT_QOS_DEFAULT;
        return RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &hqos->user_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->user_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->user_data().data_vec(vec);
    }

    fqos->entity_factory(hqos->entity_factory.autoenable_created_entities);
    return RETCODE_OK;
}

// TODO:
class DomainParticipantListenerImpl : public DomainParticipantListener
{
public:
    DomainParticipantListenerImpl() {}

    DomainParticipantListenerImpl(hmw_domain_participant_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~DomainParticipantListenerImpl() override {}

    void on_inconsistent_topic(
            Topic* topic,
            InconsistentTopicStatus status) override {}
    void on_liveliness_lost(
            DataWriter* writer,
            const LivelinessLostStatus& status) override {}
    void on_offered_deadline_missed(
            DataWriter* writer,
            const OfferedDeadlineMissedStatus& status) override {}
    void on_offered_incompatible_qos(
            DataWriter* writer,
            const OfferedIncompatibleQosStatus& status) override {}
    void on_data_on_readers(
            Subscriber* sub) override {}
    void on_sample_lost(
            DataReader* reader,
            const SampleLostStatus& status) override {}
    void on_data_available(
            DataReader* reader) override {}
    void on_sample_rejected(
            DataReader* reader,
            const SampleRejectedStatus& status) override {}
    void on_liveliness_changed(
            DataReader* reader,
            const LivelinessChangedStatus& status) override {}
    void on_requested_deadline_missed(
            DataReader* reader,
            const DeadlineMissedStatus& status) override {}
    void on_requested_incompatible_qos(
            DataReader* reader,
            const RequestedIncompatibleQosStatus& status) override {}
    void on_publication_matched(
            DataWriter* writer,
            const PublicationMatchedStatus& info) override {}
    void on_subscription_matched(
            DataReader* reader,
            const SubscriptionMatchedStatus& info) override {}

private:
    hmw_domain_participant_listener_callbacks_t callbacks_;
};

hmw_domain_participant_listener_t * 
hmw_init_domain_participant_listener(hmw_domain_participant_listener_callbacks_t * callbacks)
{
    hmw_domain_participant_listener_t * listener = hmw_domain_participant_listener_allocate();
    listener->handle_ = (void *)(new DomainParticipantListenerImpl(*callbacks));
    return listener;
}

static hmw_ret_t
hmw_status_mask_to_fastdds_statusmask(
    hmw_status_mask_t hmask,
    StatusMask * fmask)
{
    (*fmask) = StatusMask(hmask);
    return RETCODE_OK;
}

hmw_domain_participant_t * hmw_create_domain_participant(
    hmw_domain_id domain_id,
    hmw_domain_participant_qos_t * qos,
    hmw_domain_participant_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = RETCODE_OK;
    hmw_domain_participant_t * participant = hmw_domain_participant_allocate();

    DomainParticipantQos f_qos;
    ret = hmw_qos_to_fastdds_qos_participant(qos, &f_qos);
    if (!ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = hmw_status_mask_to_fastdds_statusmask(mask, &f_mask);
    if (!ret) {
        return nullptr;
    }

    participant->handle_ = DomainParticipantFactory::get_instance()->create_participant(
        domain_id, f_qos, (DomainParticipantListener *)listener->handle_, f_mask);

    return participant;
}

hmw_ret_t hmw_delete_domain_participant(hmw_domain_participant_t * participant)
{
    ReturnCode_t f_ret = DomainParticipantFactory::get_instance()->delete_participant(
        (DomainParticipant*)(participant->handle_));
    if (ReturnCode_t::RETCODE_PRECONDITION_NOT_MET == f_ret) {
        return RETCODE_PRECONDITION_NOT_MET;
    }
    if (ReturnCode_t::RETCODE_OK != f_ret) {
        return RETCODE_ERROR;
    }

    hmw_domain_participant_free(participant);
    return RETCODE_OK;
}

// PUBLISHER
static hmw_ret_t 
hmw_qos_to_fastdds_qos_publisher(
    hmw_publisher_qos_t * hqos,
    PublisherQos * fqos)
{
    if (hqos == HMW_PUBLISHER_QOS_DEFAULT) {
        (*fqos) = PUBLISHER_QOS_DEFAULT;
        return RETCODE_OK;
    }

    switch (fqos->presentation().access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            fqos->presentation().access_scope = INSTANCE_PRESENTATION_QOS; break;
        case HMW_TOPIC_PRESENTATION_QOS:
            fqos->presentation().access_scope = TOPIC_PRESENTATION_QOS; break;
        case HMW_GROUP_PRESENTATION_QOS:
            fqos->presentation().access_scope = GROUP_PRESENTATION_QOS; break;
    }
    fqos->presentation().coherent_access = hqos->presentation.coherent_access;
    fqos->presentation().ordered_access = hqos->presentation.ordered_access;

    // TODO: hmw_partition_qos_policy_t

    int seq_size = SIZE_SEQUENCE(octet, &hqos->group_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->group_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->group_data().data_vec(vec);
    }

    fqos->entity_factory().autoenable_created_entities =
        hqos->entity_factory.autoenable_created_entities;

    return RETCODE_OK;
}

// TODO:
class PublisherListenerImpl : public PublisherListener
{
public:
    PublisherListenerImpl() {}

    PublisherListenerImpl(hmw_publisher_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~PublisherListenerImpl() override {}

    void on_offered_deadline_missed(
            DataWriter* writer,
            const OfferedDeadlineMissedStatus& status) override {}
    void on_offered_incompatible_qos(
            DataWriter* writer,
            const OfferedIncompatibleQosStatus& status) override {}
    void on_liveliness_lost(
            DataWriter* writer,
            const LivelinessLostStatus& status) override {}
    void on_publication_matched(
            DataWriter* writer,
            const PublicationMatchedStatus& info) override {}

private:
    hmw_publisher_listener_callbacks_t callbacks_;
};

hmw_publisher_listener_t *
hmw_init_publisher_listener(hmw_publisher_listener_callbacks_t * callbacks)
{
    hmw_publisher_listener_t * listener = hmw_publisher_listener_allocate();
    listener->handle_ = (void *)(new PublisherListenerImpl(*callbacks));
    return listener;
}

hmw_publisher_t * hmw_domain_participant_create_publisher(
    hmw_domain_participant_t * participant,
    hmw_publisher_qos_t * qos,
    hmw_publisher_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = RETCODE_OK;
    hmw_publisher_t * publisher = hmw_publisher_allocate();

    PublisherQos f_qos;
    ret = hmw_qos_to_fastdds_qos_publisher(qos, &f_qos);
    if (!ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = hmw_status_mask_to_fastdds_statusmask(mask, &f_mask);
    if (!ret) {
        return nullptr;
    }

    publisher->handle_ = ((DomainParticipant *)(participant->handle_))->create_publisher(
        f_qos, (PublisherListener *)listener->handle_, f_mask);

    return publisher;
}

hmw_ret_t hmw_domain_participant_delete_publisher(
    hmw_domain_participant_t * participant,
    hmw_publisher_t * pub)
{
    ReturnCode_t f_ret = ((DomainParticipant *)(participant->handle_))->delete_publisher(
        (Publisher *)pub->handle_);
    if (ReturnCode_t::RETCODE_PRECONDITION_NOT_MET == f_ret) {
        return RETCODE_PRECONDITION_NOT_MET;
    }
    if (ReturnCode_t::RETCODE_OK != f_ret) {
        return RETCODE_ERROR;
    }

    return RETCODE_OK;  
}

// SUBSCRIBER
// TODO:
static hmw_ret_t 
hmw_qos_to_fastdds_qos_subscriber(
    hmw_subscriber_qos_t * hqos,
    SubscriberQos * fqos)
{
    if (hqos == HMW_SUBSCRIBER_QOS_DEFAULT) {
        (*fqos) = SUBSCRIBER_QOS_DEFAULT;
        return RETCODE_OK;
    }

    switch (fqos->presentation().access_scope) {
        default:
        case HMW_INSTANCE_PRESENTATION_QOS:
            fqos->presentation().access_scope = INSTANCE_PRESENTATION_QOS; break;
        case HMW_TOPIC_PRESENTATION_QOS:
            fqos->presentation().access_scope = TOPIC_PRESENTATION_QOS; break;
        case HMW_GROUP_PRESENTATION_QOS:
            fqos->presentation().access_scope = GROUP_PRESENTATION_QOS; break;
    }
    fqos->presentation().coherent_access = hqos->presentation.coherent_access;
    fqos->presentation().ordered_access = hqos->presentation.ordered_access;

    // TODO: hmw_partition_qos_policy_t

    int seq_size = SIZE_SEQUENCE(octet, &hqos->group_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->group_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->group_data().data_vec(vec);
    }

    fqos->entity_factory().autoenable_created_entities =
        hqos->entity_factory.autoenable_created_entities;

    return RETCODE_OK;
}

// TODO:
class SubscriberListenerImpl : public SubscriberListener
{
public:
    SubscriberListenerImpl() {}

    SubscriberListenerImpl(hmw_subscriber_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~SubscriberListenerImpl() override {}

    void on_data_on_readers(
            Subscriber* sub) {}
    void on_sample_lost(
            DataReader* reader,
            const SampleLostStatus& status) override {}
    void on_data_available(
            DataReader* reader) {}
    void on_sample_rejected(
            DataReader* reader,
            const SampleRejectedStatus& status) override {}
    void on_liveliness_changed(
            DataReader* reader,
            const LivelinessChangedStatus& status) override {}
    void on_requested_deadline_missed(
            DataReader* reader,
            const DeadlineMissedStatus& status) override {}
    void on_requested_incompatible_qos(
            DataReader* reader,
            const RequestedIncompatibleQosStatus& status) override {}
    void on_subscription_matched(
            DataReader* reader,
            const SubscriptionMatchedStatus& info) override {}

private:
    hmw_subscriber_listener_callbacks_t callbacks_;
};

hmw_subscriber_listener_t *
hmw_init_subscriber_listener(hmw_subscriber_listener_callbacks_t * callbacks)
{
    hmw_subscriber_listener_t * listener = hmw_subscriber_listener_allocate();
    listener->handle_ = (void *)(new SubscriberListenerImpl(*callbacks));
    return listener;
}

hmw_subscriber_t * hmw_domain_participant_create_subscriber(
    hmw_domain_participant_t * participant,
    hmw_subscriber_qos_t * qos,
    hmw_subscriber_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = RETCODE_OK;
    hmw_subscriber_t * subscriber = hmw_subscriber_allocate();

    SubscriberQos f_qos;
    ret = hmw_qos_to_fastdds_qos_subscriber(qos, &f_qos);
    if (!ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = hmw_status_mask_to_fastdds_statusmask(mask, &f_mask);
    if (!ret) {
        return nullptr;
    }

    subscriber->handle_ = ((DomainParticipant *)(participant->handle_))->create_subscriber(
        f_qos, (SubscriberListener *)listener->handle_, f_mask);

    return subscriber;
}

hmw_ret_t hmw_domain_participant_delete_subscriber(
    hmw_domain_participant_t * participant,
    hmw_subscriber_t * sub)
{
    ReturnCode_t f_ret = ((DomainParticipant *)(participant->handle_))->delete_subscriber(
        (Subscriber *)(sub->handle_));
    if (ReturnCode_t::RETCODE_PRECONDITION_NOT_MET == f_ret) {
        return RETCODE_PRECONDITION_NOT_MET;
    }
    if (ReturnCode_t::RETCODE_OK != f_ret) {
        return RETCODE_ERROR;
    }

    return RETCODE_OK; 
}
