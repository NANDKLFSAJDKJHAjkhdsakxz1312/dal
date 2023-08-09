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
#include "dal/allocator.h"
#include "dal/topic.h"
#include "dal_greenstonedds/utils/ReferenceCount.hpp"
#include "dal_greenstonedds/converter/StatusConverter.hpp"
#include "dal_greenstonedds/converter/StatusMaskConverter.hpp"
#include "dal_greenstonedds/converter/QosConverter.hpp"
#include "dal_greenstonedds/converter/RetTypeConverter.hpp"
#include "dal_greenstonedds/listener_impl/TopicListenerImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalTopicImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalDomainParticipantImpl.hpp"
#include "dal_greenstonedds/utils/log.hpp"
#include "dal_greenstonedds/dal/GsddsConfigLoaderInfo.hpp"

using namespace DDS;
using namespace dds::core;
using namespace dds::domain;
using namespace dds::topic;
using namespace dds::core::status;

extern GsddsConfigLoaderInfo gs_conf;

// TOPIC
dal_type_support_t* dal_create_type_support(void* type)
{
    if (!type) {
        std::cout << __LINE__ << std::endl;
        return nullptr;
    }
    dal_type_support_t* ts = dal_type_support_allocate();
    if (!ts) {
        std::cout << __LINE__ << std::endl;
        return nullptr;
    }
    ts->handle_ = type;
    if (!ts->handle_) {
        LOG_ERROR() << "TypeSupport memory allocation failed." << LOG_ENDL;
        dal_type_support_free(ts);
        return nullptr;
    }
    return ts;
}

void dal_delete_type_support(dal_type_support_t* ts)
{
    delete reinterpret_cast<TopicDataType*>(ts->handle_);
    dal_type_support_free(ts);
}

const char* dal_type_support_get_type_name(dal_type_support_t* ts)
{
    return (reinterpret_cast<TopicDataType*>(ts->handle_))->getName();
}

dal_ret_t dal_type_support_register_type(dal_type_support_t* ts,
                                         dal_domain_participant_t* participant,
                                         const char* type_name)
{
    if (ts == nullptr || participant == nullptr)
        return DAL_RETCODE_BAD_PARAMETER;

    if (type_name == nullptr || strlen(type_name) == 0)
        return DAL_RETCODE_BAD_PARAMETER;

    auto type_support = reinterpret_cast<TopicDataType*>(ts->handle_);
    auto g_participant =
        reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_)->GsddsDomainParticipant();
    std::string type_name_str(type_name);
    auto g_ret = type_support->register_type(g_participant, type_name_str);

    return RetTypeConverter::GetInstance()->ConvertRetFromGsddsToDal(g_ret);
}

dal_topic_listener_t* dal_create_topic_listener(dal_topic_listener_callbacks_t callbacks)
{
    dal_topic_listener_t* listener = dal_topic_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new TopicListenerImpl(callbacks);
    if (!listener->handle_)
        LOG_ERROR() << "TopicListenerImpl memory allocation failed." << LOG_ENDL;
    return listener;
}

dal_ret_t dal_delete_topic_listener(dal_topic_listener_t* listener)
{
    TopicListenerImpl* listener_impl = reinterpret_cast<TopicListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete topic listener because it's entity still exist." << LOG_ENDL;
        return DAL_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    dal_topic_listener_free(listener);
    return DAL_RETCODE_OK;
}

dal_topic_t* dal_domain_participant_create_topic(dal_domain_participant_t* participant,
                                                 const char* topic_name,
                                                 const char* type_name,
                                                 dal_topic_qos_t* qos,
                                                 dal_topic_listener_t* listener,
                                                 dal_status_mask_t mask)
{
    if (strlen(topic_name) == 0 || strlen(type_name) == 0) {
        LOG_ERROR_WITH_LOCATION() << "Invalid topic_name or type_name." << LOG_ENDL;
        return nullptr;
    }

    dal_ret_t ret = DAL_RETCODE_OK;
    dal_topic_t* d_topic = dal_topic_allocate();
    if (!d_topic) {
        LOG_ERROR_WITH_LOCATION() << "dal topic allocate failed." << LOG_ENDL;
        return nullptr;
    }

    GsTopicQosPtr g_qos = std::make_shared<TopicQos>();
    if (gs_conf.topic_qos) {
        g_qos = gs_conf.topic_qos;
    }

    ret = QosConverter::GetInstance()->ConvertTopicQosFromDalToGsdds(qos, g_qos);
    if (DAL_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert topic qos failed." << LOG_ENDL;
        dal_topic_free(d_topic);
        return nullptr;
    }

    StatusMask g_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToGsdds(mask, &g_mask);
    if (DAL_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert qos statusmask failed." << LOG_ENDL;
        dal_topic_free(d_topic);
        return nullptr;
    }

    TopicListenerImpl* g_listener =
        listener ? reinterpret_cast<TopicListenerImpl*>(listener->handle_) : nullptr;

    auto g_participant = (reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_))
                             ->GsddsDomainParticipant();

    auto g_topic = g_participant->create_topic(
        std::string(topic_name), std::string(type_name), *g_qos, nullptr, AllStatusMask);
    if (!g_topic) {
        LOG_ERROR_WITH_LOCATION() << "create topic failed." << LOG_ENDL;
        dal_topic_free(d_topic);
        return nullptr;
    }

    d_topic->handle_ = new DalTopicImpl(g_topic, g_listener);
    return d_topic;
}

dal_ret_t dal_domain_participant_delete_topic(dal_domain_participant_t* participant,
                                              dal_topic_t* topic)
{
    auto g_participant =
        reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_)->GsddsDomainParticipant();
    auto topic_impl = reinterpret_cast<DalTopicImpl*>(topic->handle_);
    auto g_topic = topic_impl->GsddsTopic();
    auto g_ret = g_participant->delete_topic(g_topic);
    dal_ret_t d_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToDal(g_ret);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete topic failed." << LOG_ENDL;
        return d_ret;
    }

    delete topic_impl;
    dal_topic_free(topic);
    return DAL_RETCODE_OK;
}