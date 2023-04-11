/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
*/

#include "hmw/allocator.h"
#include "hmw/topic.h"
#include "hmw_fastdds/utils/ReferenceCount.hpp"
#include "hmw_fastdds/converter/StatusConverter.hpp"
#include "hmw_fastdds/converter/StatusMaskConverter.hpp"
#include "hmw_fastdds/converter/QosConverter.hpp"
#include "hmw_fastdds/converter/RetTypeConverter.hpp"
#include "hmw_fastdds/listener_impl/TopicListenerImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_fastdds/utils/log.hpp"
#include <fastdds/dds/topic/TypeSupport.hpp>

using namespace eprosima::fastdds::dds;

hmw_type_support_t* hmw_create_type_support(void* type)
{
    auto ts = hmw_type_support_allocate();
    ts->handle_ = new TypeSupport(reinterpret_cast<TopicDataType*>(type));
    if (!ts->handle_) {
        LOG_ERROR() << "TypeSupport memory allocation failed." << LOG_ENDL;
        hmw_type_support_free(ts);
        return nullptr;
    }

    return ts;
}

void hmw_delete_type_support(hmw_type_support_t* ts)
{
    delete reinterpret_cast<TypeSupport*>(ts->handle_);
    hmw_type_support_free(ts);
}

const char* hmw_type_support_get_type_name(hmw_type_support_t* ts)
{
    return reinterpret_cast<TypeSupport*>(ts->handle_)->get_type_name().c_str();
}

hmw_ret_t hmw_type_support_register_type(hmw_type_support_t* ts,
                                         hmw_domain_participant_t* participant,
                                         const char* type_name)
{
    if (ts == nullptr || participant == nullptr)
        return HMW_RETCODE_BAD_PARAMETER;

    if (type_name == nullptr || strlen(type_name) == 0)
        return HMW_RETCODE_BAD_PARAMETER;

    auto type_support = reinterpret_cast<TypeSupport*>(ts->handle_);
    auto f_participant = reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
                             ->FastddsDomainParticipant();
    auto f_ret = type_support->register_type(f_participant);
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
}

hmw_topic_listener_t* hmw_create_topic_listener(hmw_topic_listener_callbacks_t callbacks)
{
    auto listener = hmw_topic_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new TopicListenerImpl(callbacks);
    if (!listener->handle_)
        LOG_ERROR() << "TopicListenerImpl memory allocation failed." << LOG_ENDL;
    return listener;
}

hmw_ret_t hmw_delete_topic_listener(hmw_topic_listener_t* listener)
{
    auto f_listener_impl = reinterpret_cast<TopicListenerImpl*>(listener->handle_);
    if (f_listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete topic listener because it's entity still exist." << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete f_listener_impl;
    hmw_topic_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_topic_t* hmw_domain_participant_create_topic(hmw_domain_participant_t* participant,
                                                 const char* topic_name,
                                                 const char* type_name,
                                                 hmw_topic_qos_t* qos,
                                                 hmw_topic_listener_t* listener,
                                                 hmw_status_mask_t mask)
{
    hmw_ret_t h_ret = HMW_RETCODE_OK;
    auto h_topic = hmw_topic_allocate();
    if (!h_topic) {
        LOG_ERROR_WITH_LOCATION() << "hmw topic allocate failed." << LOG_ENDL;
        return nullptr;
    }

    TopicQos f_qos;
    h_ret = QosConverter::GetInstance()->ConvertTopicQosFromHmwToFastdds(qos, &f_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert topic qos failed." << LOG_ENDL;
        return nullptr;
    }

    StatusMask f_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert qos statusmask failed." << LOG_ENDL;
        return nullptr;
    }

    auto f_listener = listener ? reinterpret_cast<TopicListenerImpl*>(listener->handle_) : nullptr;
    auto f_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                             ->FastddsDomainParticipant();
    auto f_topic = f_participant->create_topic(topic_name, type_name, f_qos, f_listener, f_mask);
    if (!f_topic) {
        LOG_ERROR_WITH_LOCATION() << "create topic failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    h_topic->handle_ = new HmwTopicImpl(f_topic, f_listener);
    return h_topic;
}

hmw_ret_t hmw_domain_participant_delete_topic(hmw_domain_participant_t* participant,
                                              hmw_topic_t* topic)
{
    auto f_participant = reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
                             ->FastddsDomainParticipant();
    auto topic_impl = reinterpret_cast<HmwTopicImpl*>(topic->handle_);
    auto f_topic = topic_impl->FastddsTopic();
    auto f_ret = f_participant->delete_topic(f_topic);
    auto h_ret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete topic failed." << LOG_ENDL;
        return h_ret;
    }

    delete topic_impl;
    hmw_topic_free(topic);
    return HMW_RETCODE_OK;
}