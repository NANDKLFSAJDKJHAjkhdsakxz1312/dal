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

#include <unordered_map>
#include "hmw/allocator.h"
#include "hmw/topic.h"
#include "hmw_cyclonedds/utils/ReferenceCount.hpp"
#include "hmw_cyclonedds/converter/StatusConverter.hpp"
#include "hmw_cyclonedds/converter/StatusMaskConverter.hpp"
#include "hmw_cyclonedds/converter/QosConverter.hpp"
#include "hmw_cyclonedds/converter/RetTypeConverter.hpp"
#include "hmw_cyclonedds/listener_impl/TopicListenerImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_cyclonedds/utils/log.hpp"
#include "hmw_cyclonedds/utils/TopicDescriptorManager.hpp"

hmw_type_support_t* hmw_create_type_support(void* type)
{
    auto ts = hmw_type_support_allocate();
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
    if (ts == nullptr || ts->handle_ == nullptr) return;
    dds_topic_descriptor_t *descriptor = reinterpret_cast<dds_topic_descriptor_t*>(ts->handle_);
    std::string type_name = std::string(descriptor->m_typename);

    TopicDescriptorManager::GetInstance()->RemoveTopicByTypeName(type_name);
    hmw_type_support_free(ts);
}

const char* hmw_type_support_get_type_name(hmw_type_support_t* ts)
{
    return reinterpret_cast<dds_topic_descriptor_t*>(ts->handle_)->m_typename;
}

hmw_ret_t hmw_type_support_register_type(hmw_type_support_t* ts,
                                         hmw_domain_participant_t* participant,
                                         const char* type_name)
{
    if (ts == nullptr || participant == nullptr)
        return HMW_RETCODE_BAD_PARAMETER;

    if (type_name == nullptr || strlen(type_name) == 0)
        return HMW_RETCODE_BAD_PARAMETER;

    auto descriptor = reinterpret_cast<dds_topic_descriptor_t*>(ts->handle_);
    std::string type_name_str = std::string(type_name);
    dds_entity_t c_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                                    ->CycloneddsDomainParticipant();
    TopicDescriptorManager::GetInstance()->AddTopic(c_participant, type_name_str, descriptor);
    return HMW_RETCODE_OK;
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
    auto c_listener_impl = reinterpret_cast<TopicListenerImpl*>(listener->handle_);
    if (c_listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete topic listener because it's entity still exist." << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete c_listener_impl;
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

    dds_entity_t c_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                             ->CycloneddsDomainParticipant();
    if (c_participant < 0) {
        LOG_ERROR_WITH_LOCATION() << "cyclone participant is invalid." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    std::string type_name_str = std::string(type_name);
    auto descriptor_ptr = TopicDescriptorManager::GetInstance()->GetTopic(c_participant, type_name_str);
    if (!descriptor_ptr) {
        LOG_ERROR_WITH_LOCATION() << "not registered type_name." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    auto c_listener_impl = listener ? reinterpret_cast<TopicListenerImpl*>(listener->handle_) : nullptr;
    dds_listener_t *c_listener = NULL;
    if (c_listener_impl != nullptr) {
        c_listener = c_listener_impl->CycloneDDSListener();
    }

    dds_qos_t *c_qos = dds_create_qos();
    h_ret = QosConverter::GetInstance()->ConvertTopicQosFromHmwToCyclonedds(qos, c_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert topic qos failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        dds_delete_qos(c_qos);
        return nullptr;
    }

    dds_entity_t c_topic = dds_create_topic(c_participant, descriptor_ptr, topic_name, c_qos, c_listener);
    dds_delete_qos(c_qos);
    if (c_topic < 0) {
        LOG_ERROR_WITH_LOCATION() << "create topic failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    h_topic->handle_ = new HmwTopicImpl(c_topic, c_listener_impl);

    uint32_t c_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToCyclonedds(mask, &c_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert topic statusmask failed." << LOG_ENDL;
        return h_topic;
    }
    if (c_mask == 0u) {
        c_mask = CYCLONE_TOPIC_STATUS_MASK;
    }
    if (dds_set_status_mask(c_topic, c_mask) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "set topic status mask failed." << LOG_ENDL;
        return h_topic;
    }

    return h_topic;
}

hmw_ret_t hmw_domain_participant_delete_topic(hmw_domain_participant_t* participant,
                                              hmw_topic_t* topic)
{
    auto topic_impl = reinterpret_cast<HmwTopicImpl*>(topic->handle_);
    dds_entity_t c_topic = topic_impl->CycloneddsTopic();
    dds_return_t c_ret = dds_delete(c_topic);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromCycloneddsToHmw(c_ret);
    if (h_ret != HMW_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete datareader failed." << ", c_ret = " << c_ret << LOG_ENDL;
        return h_ret;
    }
    delete topic_impl;
    hmw_topic_free(topic);
    return HMW_RETCODE_OK;
}