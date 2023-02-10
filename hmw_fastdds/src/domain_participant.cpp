#include <iostream>

#include "hmw/allocator.h"

#include "hmw/domain_participant.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"

#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>

#include <fastdds/dds/subscriber/SampleInfo.hpp>

using namespace eprosima::fastdds::dds;

// PARTICIPANT
hmw_domain_participant_t * hmw_create_domain_participant(
    hmw_domain_id domain_id,
    DomainParticipantQos_t * qos,
    hmw_domain_participant_listener_t * listener,
    StatusMask_t mask)
{
    hmw_domain_participant_t * participant = hmw_domain_participant_allocate();

    DomainParticipantQos participantQos;
    auto factory = DomainParticipantFactory::get_instance();
    participant->handle_ = factory->create_participant(domain_id, participantQos);

    return participant;
}

hmw_ReturnCode_t hmw_delete_domain_participant(hmw_domain_participant_t * participant)
{
    hmw_domain_participant_free(participant);
    return RETCODE_OK;
}

// PUBLISHER
hmw_publisher_t * hmw_domain_participant_create_publisher(
    hmw_domain_participant_t * participant,
    PublisherQos_t * qos,
    hmw_publisher_listener_t * listener,
    StatusMask_t mask)
{
    hmw_publisher_t * publisher = hmw_publisher_allocate();
    publisher->handle_ = ((DomainParticipant *)(participant->handle_))->create_publisher(
        PUBLISHER_QOS_DEFAULT, nullptr);

    return publisher;
}

hmw_ReturnCode_t hmw_domain_participant_delete_publisher(
    hmw_domain_participant_t * participant,
    hmw_publisher_t * pub)
{
    ((DomainParticipant *)(participant->handle_))->delete_publisher(
        (Publisher *)pub->handle_);
    return RETCODE_OK;  
}

// SUBSCRIBER
hmw_subscriber_t * hmw_domain_participant_create_subscriber(
    hmw_domain_participant_t * participant,
    SubscriberQos_t * qos,
    hmw_subscriber_listener_t * sub_listener,
    StatusMask_t mask)
{
    hmw_subscriber_t * subscriber = hmw_subscriber_allocate();
    subscriber->handle_ = ((DomainParticipant *)(participant->handle_))->create_subscriber(
        SUBSCRIBER_QOS_DEFAULT, nullptr);

    return subscriber;
}

hmw_ReturnCode_t hmw_domain_participant_delete_subscriber(
    hmw_domain_participant_t * participant,
    hmw_subscriber_t * sub)
{
    ((DomainParticipant *)(participant->handle_))->delete_subscriber(
        (Subscriber *)(sub->handle_));
    return RETCODE_OK; 
}
