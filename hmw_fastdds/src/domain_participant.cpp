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
// TODO
static hmw_ret_t 
hmw_qos_to_fastdds_qos_participant(
    hmw_domain_participant_qos_t * hqos,
    DomainParticipantQos * fqos)
{
    if (HMW_PARTICIPANT_QOS_DEFAULT == hqos) {
        (*fqos) = PARTICIPANT_QOS_DEFAULT;
        return RETCODE_OK;
    }

    if (0l != SIZE_SEQUENCE(char, &hqos->user_data.value)) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        // TODO
        // put all hqos.user_data's oct to vec
        fqos->user_data(vec);
    }

    fqos->entity_factory(hqos->entity_factory.autoenable_created_entities);

    return RETCODE_OK;
}

// TODO
static hmw_ret_t
hmw_listener_to_fastdds_listener_participant(
    hmw_domain_participant_listener_t * hlistener,
    DomainParticipantListener * flistener)
{
    return RETCODE_OK;
}

static hmw_ret_t
hmw_statusmask_to_fastdds_statusmask(
    hmw_statusmask_t hmask,
    StatusMask * fmask
)
{
    return RETCODE_OK;
}

hmw_domain_participant_t * hmw_create_domain_participant(
    hmw_domain_id domain_id,
    hmw_domain_participant_qos_t * qos,
    hmw_domain_participant_listener_t * listener,
    hmw_statusmask_t mask)
{
    hmw_ret_t ret = RETCODE_OK;
    hmw_domain_participant_t * participant = hmw_domain_participant_allocate();

    DomainParticipantQos f_qos;
    ret = hmw_qos_to_fastdds_qos_participant(qos, &f_qos);
    if (!ret) {
        return nullptr;
    }

    DomainParticipantListener f_listener;
    if (!listener) {
        ret = hmw_listener_to_fastdds_listener_participant(listener, &f_listener);
        if (!ret) {
            return nullptr;
        }
    }

    StatusMask f_mask;
    ret = hmw_statusmask_to_fastdds_statusmask(mask, &f_mask);
    if (!ret) {
        return nullptr;
    }

    participant->handle_ = DomainParticipantFactory::get_instance()->create_participant(
        domain_id, f_qos, &f_listener, f_mask);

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
// TODO
static hmw_ret_t 
hmw_qos_to_fastdds_qos_publisher(
    hmw_publisher_qos_t * hqos,
    PublisherQos * fqos)
{
    if (HMW_PUBLISHER_QOS_DEFAULT == hqos) {
        (*fqos) = PUBLISHER_QOS_DEFAULT;
        return RETCODE_OK;
    }

    // TODO
    return RETCODE_OK;
}

// TODO
static hmw_ret_t
hmw_listener_to_fastdds_listener_publisher(
    hmw_publisher_listener_t * hlistener,
    PublisherListener * flistener)
{
    return RETCODE_OK;
}

hmw_publisher_t * hmw_domain_participant_create_publisher(
    hmw_domain_participant_t * participant,
    hmw_publisher_qos_t * qos,
    hmw_publisher_listener_t * listener,
    hmw_statusmask_t mask)
{
    hmw_ret_t ret = RETCODE_OK;
    hmw_publisher_t * publisher = hmw_publisher_allocate();

    PublisherQos f_qos;
    ret = hmw_qos_to_fastdds_qos_publisher(qos, &f_qos);
    if (!ret) {
        return nullptr;
    }

    PublisherListener f_listener;
    if (!listener) {
        ret = hmw_listener_to_fastdds_listener_publisher(listener, &f_listener);
        if (!ret) {
            return nullptr;
        }
    }

    StatusMask f_mask;
    ret = hmw_statusmask_to_fastdds_statusmask(mask, &f_mask);
    if (!ret) {
        return nullptr;
    }

    publisher->handle_ = ((DomainParticipant *)(participant->handle_))->create_publisher(
        f_qos, &f_listener, f_mask);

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
// TODO
static hmw_ret_t 
hmw_qos_to_fastdds_qos_subscriber(
    hmw_subscriber_qos_t * hqos,
    SubscriberQos * fqos)
{
    if (HMW_SUBSCRIBER_QOS_DEFAULT == hqos) {
        (*fqos) = SUBSCRIBER_QOS_DEFAULT;
        return RETCODE_OK;
    }

    // TODO
    return RETCODE_OK;
}

// TODO
static hmw_ret_t
hmw_listener_to_fastdds_listener_subscriber(
    hmw_subscriber_listener_t * hlistener,
    SubscriberListener * flistener)
{
    return RETCODE_OK;
}

hmw_subscriber_t * hmw_domain_participant_create_subscriber(
    hmw_domain_participant_t * participant,
    hmw_subscriber_qos_t * qos,
    hmw_subscriber_listener_t * listener,
    hmw_statusmask_t mask)
{
    hmw_ret_t ret = RETCODE_OK;
    hmw_subscriber_t * subscriber = hmw_subscriber_allocate();

    SubscriberQos f_qos;
    ret = hmw_qos_to_fastdds_qos_subscriber(qos, &f_qos);
    if (!ret) {
        return nullptr;
    }

    SubscriberListener f_listener;
    if (!listener) {
        ret = hmw_listener_to_fastdds_listener_subscriber(listener, &f_listener);
        if (!ret) {
            return nullptr;
        }
    }

    StatusMask f_mask;
    ret = hmw_statusmask_to_fastdds_statusmask(mask, &f_mask);
    if (!ret) {
        return nullptr;
    }

    subscriber->handle_ = ((DomainParticipant *)(participant->handle_))->create_subscriber(
        f_qos, &f_listener, f_mask);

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
