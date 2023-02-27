/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include <atomic>

#include "hmw/allocator.h"
#include "hmw/topic.h"
#include "hmw_fastdds/ref_count.h"
#include "hmw_fastdds/entity_impl.h"
#include "hmw_fastdds/StatusConverter.hpp"
#include "hmw_fastdds/StatusMaskConverter.hpp"
#include "hmw_fastdds/QosConverter.hpp"
#include "hmw_fastdds/RetTypeConverter.hpp"
#include "hmw_fastdds/TopicListenerImpl.hpp"
#include "hmw_fastdds/HmwTopicImpl.hpp"
#include "hmw_fastdds/HmwDomainParticipantImpl.hpp"

#include <fastdds/dds/topic/TypeSupport.hpp>

using namespace eprosima::fastdds::dds;

// TOPIC
hmw_type_support_t * hmw_create_type_support(void * type)
{
    hmw_type_support_t * ts = hmw_type_support_allocate();
    ts->handle_ = (void *)(new TypeSupport((TopicDataType *) type));
    return ts;
}

void hmw_delete_type_support(hmw_type_support_t * ts)
{
    delete((hmw_type_support_t *)ts->handle_);
    hmw_type_support_free(ts);
}

const char * hmw_type_support_get_type_name(hmw_type_support_t * ts)
{
    return ((TypeSupport *)ts->handle_)->get_type_name().c_str();
}

hmw_ret_t hmw_type_support_register_type(
    hmw_type_support_t * ts,
    hmw_domain_participant_t * participant,
    const char * type_name)
{
    if (ts == nullptr || participant == nullptr)
        return HMW_RETCODE_BAD_PARAMETER;
    
    if (type_name == nullptr || strlen(type_name) == 0)
        return HMW_RETCODE_BAD_PARAMETER;
    
    ReturnCode_t fret = ((TypeSupport *)ts->handle_)->register_type(
        (DomainParticipant *)participant->handle_);
    
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);
}

hmw_topic_listener_t *
hmw_create_topic_listener(hmw_topic_listener_callbacks_t * callbacks)
{
    hmw_topic_listener_t * listener = hmw_topic_listener_allocate();
    listener->handle_ = (void *)(new TopicListenerImpl(*callbacks));
    return listener;
}

hmw_ret_t hmw_delete_topic_listener(hmw_topic_listener_t * listener)
{
    TopicListenerImpl* f_listener_impl =
        (TopicListenerImpl *)((hmw_topic_listener_t *)listener->handle_);
    if (f_listener_impl->ref_count.Get() > 0){
        std::cerr <<
            "[hmw][ERROR]: can't delete topic listener because it's entity still exist."
            << std::endl;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete((hmw_topic_listener_t *)listener->handle_);
    hmw_topic_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_topic_t * hmw_domain_participant_create_topic(
    hmw_domain_participant_t * participant,
    const char * topic_name,
    const char * type_name,
    hmw_topic_qos_t * qos,
    hmw_topic_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_topic_t * topic = hmw_topic_allocate();

    TopicQos f_qos;
    ret = QosConverter::GetInstance()->ConvertTopicQosFromHmwToFastdds(
        qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    TopicListenerImpl * f_listener = 
        listener ? (TopicListenerImpl *)listener->handle_ : nullptr;

    Topic * f_topic = ((HmwDomainParticipantImpl *)(participant->handle_))->
        fastddsDomainParticipant()->create_topic(topic_name, type_name, f_qos, f_listener, f_mask);
    if (f_topic) {
        topic->handle_ = new HmwTopicImpl(f_topic, f_listener);
    }

    return topic;
}

hmw_ret_t hmw_domain_participant_delete_topic(
    hmw_domain_participant_t * participant,
    hmw_topic_t * topic)
{
    Topic * f_topic = ((HmwTopicImpl *)topic->handle_)->fastddsTopic();
    ReturnCode_t fret = ((HmwDomainParticipantImpl *)(participant->handle_))->
        fastddsDomainParticipant()->delete_topic(f_topic);
    
    hmw_ret_t hret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    delete ((HmwTopicImpl *)topic->handle_);
    hmw_topic_free(topic);
    return HMW_RETCODE_OK;
}