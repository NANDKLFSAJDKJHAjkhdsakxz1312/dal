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

#include <dcps/core/TypeSupport.h>
#include <rtps/TopicDataType.h>
#include "hmw/allocator.h"
#include "hmw/topic.h"
#include "hmw_greenstonedds/utils/ReferenceCount.hpp"
#include "hmw_greenstonedds/converter/StatusConverter.hpp"
#include "hmw_greenstonedds/converter/StatusMaskConverter.hpp"
#include "hmw_greenstonedds/converter/QosConverter.hpp"
#include "hmw_greenstonedds/converter/RetTypeConverter.hpp"
#include "hmw_greenstonedds/listener_impl/TopicListenerImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_greenstonedds/utils/log.hpp"
#include "hmw_greenstonedds/hmw/GsddsConfigLoaderInfo.hpp"

using namespace DDS;
using namespace dds::core;
using namespace dds::domain;
using namespace dds::topic;
using namespace dds::core::status;

extern GsddsConfigLoaderInfo gs_conf;

// TOPIC
hmw_type_support_t* hmw_create_type_support(void* type)
{
    if (!type) {
        std::cout << __LINE__ << std::endl;
        return nullptr;
    }
    hmw_type_support_t* ts = hmw_type_support_allocate();
    if (!ts) {
        std::cout << __LINE__ << std::endl;
        return nullptr;
    }
    ts->handle_ = type;
    if (!ts->handle_) {
        LOG_ERROR() << "TypeSupport memory allocation failed." << LOG_ENDL;
        hmw_type_support_free(ts);
        return nullptr;
    }
    return ts;
}

void hmw_delete_type_support(hmw_type_support_t* ts)
{
    delete reinterpret_cast<TopicDataType*>(ts->handle_);
    hmw_type_support_free(ts);
}

const char* hmw_type_support_get_type_name(hmw_type_support_t* ts)
{
    return (reinterpret_cast<TopicDataType*>(ts->handle_))->getName();
}

hmw_ret_t hmw_type_support_register_type(hmw_type_support_t* ts,
                                         hmw_domain_participant_t* participant,
                                         const char* type_name)
{
    if (ts == nullptr || participant == nullptr)
        return HMW_RETCODE_BAD_PARAMETER;

    if (type_name == nullptr || strlen(type_name) == 0)
        return HMW_RETCODE_BAD_PARAMETER;

    auto type_support = reinterpret_cast<TopicDataType*>(ts->handle_);
    auto g_participant =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)->GsddsDomainParticipant();
    std::string type_name_str(type_name);
    auto g_ret = type_support->register_type(g_participant, type_name_str);

    return RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
}

hmw_topic_listener_t* hmw_create_topic_listener(hmw_topic_listener_callbacks_t callbacks)
{
    hmw_topic_listener_t* listener = hmw_topic_listener_allocate();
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
    TopicListenerImpl* listener_impl = reinterpret_cast<TopicListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete topic listener because it's entity still exist." << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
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
    if (strlen(topic_name) == 0 || strlen(type_name) == 0) {
        LOG_ERROR_WITH_LOCATION() << "Invalid topic_name or type_name." << LOG_ENDL;
        return nullptr;
    }

    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_topic_t* h_topic = hmw_topic_allocate();
    if (!h_topic) {
        LOG_ERROR_WITH_LOCATION() << "hmw topic allocate failed." << LOG_ENDL;
        return nullptr;
    }

    GsTopicQosPtr g_qos = std::make_shared<TopicQos>();
    if (gs_conf.topic_qos) {
        g_qos = gs_conf.topic_qos;
    }

    ret = QosConverter::GetInstance()->ConvertTopicQosFromHmwToGsdds(qos, g_qos);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert topic qos failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    StatusMask g_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToGsdds(mask, &g_mask);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert qos statusmask failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    TopicListenerImpl* g_listener =
        listener ? reinterpret_cast<TopicListenerImpl*>(listener->handle_) : nullptr;

    auto g_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                             ->GsddsDomainParticipant();

    auto g_topic = g_participant->create_topic(
        std::string(topic_name), std::string(type_name), *g_qos, nullptr, AllStatusMask);
    if (!g_topic) {
        LOG_ERROR_WITH_LOCATION() << "create topic failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    h_topic->handle_ = new HmwTopicImpl(g_topic, g_listener);
    return h_topic;
}

hmw_ret_t hmw_domain_participant_delete_topic(hmw_domain_participant_t* participant,
                                              hmw_topic_t* topic)
{
    auto g_participant =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)->GsddsDomainParticipant();
    auto topic_impl = reinterpret_cast<HmwTopicImpl*>(topic->handle_);
    auto g_topic = topic_impl->GsddsTopic();
    auto g_ret = g_participant->delete_topic(g_topic);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete topic failed." << LOG_ENDL;
        return h_ret;
    }

    delete topic_impl;
    hmw_topic_free(topic);
    return HMW_RETCODE_OK;
}