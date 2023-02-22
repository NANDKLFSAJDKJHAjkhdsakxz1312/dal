/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include "hmw/allocator.h"
#include "hmw/topic.h"
#include "hmw_fastdds/status_convert.h"
#include "hmw_fastdds/statusmask_convert.h"
#include "hmw_fastdds/qos_convert.h"
#include "hmw_fastdds/ret_type_convert.h"

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/topic/TopicListener.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>

#include "HelloWorldPubSubTypes.h"

using namespace eprosima::fastdds::dds;

// TOPIC
class TopicListenerImpl : public TopicListener
{
public:
    TopicListenerImpl() {}

    TopicListenerImpl(hmw_topic_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~TopicListenerImpl() override {}

    void on_inconsistent_topic(
        Topic* topic,
        InconsistentTopicStatus status) override {
            if (callbacks_.on_inconsistent_topic == nullptr) 
                return;
            hmw_topic_t  hmw_topic;
            hmw_inconsistent_topic_status_t hmw_status;
            hmw_topic.handle_ = static_cast<void *>(topic);
            if (!hmw_convert_inconsistent_topic_status_from_fastdds_to_hmw(
                &status, &hmw_status))
                return;
            (callbacks_.on_inconsistent_topic)(&hmw_topic, &hmw_status);
        }

private:
    hmw_topic_listener_callbacks_t callbacks_;
};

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
    
    return hmw_convert_ret_from_fastdds_to_hmw(fret);
}

hmw_topic_listener_t *
hmw_init_topic_listener(hmw_topic_listener_callbacks_t * callbacks)
{
    hmw_topic_listener_t * listener = hmw_topic_listener_allocate();
    listener->handle_ = (void *)(new TopicListenerImpl(*callbacks));
    return listener;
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
    ret = hmw_convert_topic_qos_from_hmw_to_fastdds(qos, &f_qos);
    if (!ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = hmw_convert_statusmask_from_hmw_to_fastdds(mask, &f_mask);
    if (!ret) {
        return nullptr;
    }

    TypeSupport type = (TypeSupport)new HelloWorldPubSubType();
    type.register_type((DomainParticipant *)(participant->handle_));

    topic->handle_ = ((DomainParticipant *)(participant->handle_))->create_topic(
        topic_name, type_name, f_qos, (TopicListener *)listener->handle_, f_mask);

    return topic;
}

hmw_ret_t hmw_domain_participant_delete_topic(
    hmw_domain_participant_t * participant,
    hmw_topic_t * topic)
{
    ((DomainParticipant *)(participant->handle_))->delete_topic(
        (Topic *)topic->handle_);
    return HMW_RETCODE_OK;
}