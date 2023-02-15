#include "hmw/allocator.h"
#include "hmw/topic.h"

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>

#include "HelloWorldPubSubTypes.h"

using namespace eprosima::fastdds::dds;

// TOPIC
hmw_topic_t * hmw_domain_participant_create_topic(
    hmw_domain_participant_t * participant,
    const char * topic_name,
    const char * type_name,
    hmw_topic_qos_t * qos,
    hmw_topic_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_topic_t * topic = hmw_topic_allocate();

    TypeSupport type = (TypeSupport)new HelloWorldPubSubType();
    type.register_type((DomainParticipant *)(participant->handle_));

    topic->handle_ = ((DomainParticipant *)(participant->handle_))->create_topic(
        "HelloWorldTopic", "HelloWorld", TOPIC_QOS_DEFAULT);

    return topic;
}

hmw_ret_t hmw_domain_participant_delete_topic(
    hmw_domain_participant_t * participant,
    hmw_topic_t * topic)
{
    ((DomainParticipant *)(participant->handle_))->delete_topic(
        (Topic *)topic->handle_);
    return RETCODE_OK;
}