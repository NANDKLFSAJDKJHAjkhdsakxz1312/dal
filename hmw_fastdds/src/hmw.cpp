#include <iostream>

#include "hmw/init.h"
#include "hmw/hmw.h"
#include "hmw/types.h"
#include "hmw/allocators.h"

#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>

#include "HelloWorldPubSubTypes.h"

using namespace eprosima::fastdds::dds;

void hmw_1(void)
{
    std::cout << "hmw_1" << std::endl;
}

int hmw_2(int a)
{
    std::cout << "hmw_2:" << a << std::endl;

    return 0;
}

void hmw_3(struct hmw_ds * ds)
{
    std::cout << "hmw_3: a = " << ds->_a  << ", b = " << ds->_b << std::endl;
}

void hmw_4(int a, int b)
{
    std::cout << "hmw_4: " << a+b << std::endl;
}

// PARTICIPANT
hmw_domain_participant_t *
hmw_create_domain_participant(
    int16_t domain_id,
    hmw_qos_descriptor_t * qos)
{
    hmw_domain_participant_t * participant = hmw_domain_participant_allocate();

    DomainParticipantQos participantQos;
    participant->data = 
        DomainParticipantFactory::get_instance()->create_participant(domain_id, participantQos);

    return participant;
}

hmw_ret_t
hmw_destroy_domain_participant(hmw_domain_participant_t * participant)
{
    hmw_domain_participant_free(participant);
    return HMW_RET_OK;
}

// TOPIC
hmw_topic_t *
hmw_create_topic(
    hmw_domain_participant_t * participant,
    char * name)
{
    hmw_topic_t * topic = hmw_topic_allocate();

    TypeSupport * type = new HelloWorldPubSubType();
    type->register_type(participant->data);

    topic->name = name;
    topic->data = participant->data->create_topic(topic->name, type, TOPIC_QOS_DEFAULT);
    topic->participant = participant;

    return topic;
}

hmw_ret_t
hmw_destroy_topic(hmw_topic_t * topic)
{
    topic->participant->delete_topic((Topic *)topic->data);
    return HMW_RET_OK;
}

// PUBLISHER
hmw_publisher_t
hmw_create_publisher(
    hmw_domain_participant_t * participant
    hmw_qos_descriptor_t * qos)
{
    hmw_publisher_t * publisher = hmw_publisher_allocate();
    publisher->data = (DomainParticipant *)(participant->data)->create_publisher(
        PUBLISHER_QOS_DEFAULT, nullptr);

    return publisher;
}

hmw_ret_t
hmw_destroy_publisher(hmw_publisher_t * publisher)
{
    publisher->participant->delete_publisher((Publisher *)publisher->data);
    return HMW_RET_OK;
}

// SUBSCRIBER
hmw_subscriber_t
hmw_create_subscriber(
    hmw_domain_participant_t * participant
    hmw_qos_descriptor_t * qos)
{
    hmw_subscriber_t * subscriber = hmw_subscriber_allocate();
    subscriber->data = (DomainParticipant *)(participant->data)->create_subscriber(
        SUBSCRIBER_QOS_DEFAULT, nullptr);

    return subscriber;
}

hmw_ret_t
hmw_destroy_subscriber(hmw_subscriber_t * subscriber)
{
    subscriber->participant->delete_subscriber((Subscriber *)subscriber->data);
    return HMW_RET_OK;
}