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
#include "hmw_cyclonedds/utils/TopicSertypeManager.hpp"

#include "hmw_utils/StrHelper.hpp"
#include "hmw_utils/MsgLibLoader.hpp"

#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "MessageTypeSupport.hpp"
#include "serdata.hpp"
#include "TypeSupport2.hpp"

using MessageTypeSupport_c =
    rmw_cyclonedds_cpp::MessageTypeSupport<rosidl_typesupport_introspection_c__MessageMembers>;
using MessageTypeSupport_cpp =
    rmw_cyclonedds_cpp::MessageTypeSupport<rosidl_typesupport_introspection_cpp::MessageMembers>;

static bool is_type_self_contained(const rosidl_message_type_support_t* type_supports)
{
    auto ts = get_message_typesupport_handle(
        type_supports, rosidl_typesupport_introspection_cpp::typesupport_identifier);
    if (ts != nullptr) {  // CPP typesupport
        auto members =
            static_cast<const rosidl_typesupport_introspection_cpp::MessageMembers*>(ts->data);
        MessageTypeSupport_cpp mts(members);
        return mts.is_type_self_contained();
    }
    else {
        ts = get_message_typesupport_handle(type_supports,
                                            rosidl_typesupport_introspection_c__identifier);
        if (ts != nullptr) {  // C typesupport
            auto members =
                static_cast<const rosidl_typesupport_introspection_c__MessageMembers*>(ts->data);
            MessageTypeSupport_c mts(members);
            return mts.is_type_self_contained();
        }
        else {
            RMW_SET_ERROR_MSG("Non supported type-supported");
            return false;
        }
    }
}

hmw_type_support_t* hmw_create_type_support(void* type_support)
{
    if (!type_support) {
        LOG_ERROR() << "TypeSupport is null. " << LOG_ENDL;
        return nullptr;
    }

    // fully qualified name
    const char* fqname = static_cast<const char*>(type_support);
    if (!MsgLibLoader::loadLibrary(fqname)) {
        LOG_ERROR() << "Load msg lib failed." << LOG_ENDL;
        return nullptr;
    }

    void* func = MsgLibLoader::getFunction(fqname);
    if (!func) {
        LOG_ERROR() << "Get function failed." << LOG_ENDL;
        return nullptr;
    }

    const rosidl_message_type_support_t* ts_handles =
        reinterpret_cast<const rosidl_message_type_support_t* (*)()>(func)();
    if (!ts_handles) {
        LOG_ERROR() << "Get message type supports failed." << LOG_ENDL;
        return nullptr;
    }

    const rosidl_message_type_support_t* ts_handle = get_message_typesupport_handle(
        ts_handles, rosidl_typesupport_introspection_cpp::typesupport_identifier);
    if (!ts_handle) {
        LOG_ERROR() << "Get message type support handle failed." << LOG_ENDL;
        return nullptr;
    }

    bool is_fixed_type = is_type_self_contained(ts_handle);
    uint32_t sample_size = static_cast<uint32_t>(rmw_cyclonedds_cpp::get_message_size(ts_handle));
    auto sertype = create_sertype(
        ts_handle->typesupport_identifier,
        create_message_type_support(ts_handle->data, ts_handle->typesupport_identifier),
        false,
        rmw_cyclonedds_cpp::make_message_value_type(ts_handles),
        sample_size,
        is_fixed_type);

    auto ts = hmw_type_support_allocate();
    ts->handle_ = sertype;
    ts->type_name_ = hmw_strdup(fqname);

    return ts;
}

void hmw_delete_type_support(hmw_type_support_t* ts)
{
    if (ts == nullptr || ts->handle_ == nullptr)
        return;

    TopicSertypeManager::GetInstance()->RemoveTopicByTypeName(ts->type_name_);
    hmw_type_support_free(ts);
}

const char* hmw_type_support_get_type_name(hmw_type_support_t* ts)
{
    return ts->type_name_;
}

hmw_ret_t hmw_type_support_register_type(hmw_type_support_t* ts,
                                         hmw_domain_participant_t* participant,
                                         const char* type_name)
{
    if (ts == nullptr || participant == nullptr)
        return HMW_RETCODE_BAD_PARAMETER;

    if (type_name == nullptr || strlen(type_name) == 0)
        return HMW_RETCODE_BAD_PARAMETER;

    std::string type_name_str = std::string(type_name);
    struct sertype_rmw* sertype = reinterpret_cast<struct sertype_rmw*>(ts->handle_);
    dds_entity_t c_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                                     ->CycloneddsDomainParticipant();
    TopicSertypeManager::GetInstance()->AddTopic(c_participant, type_name_str, sertype);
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
    auto sertype = TopicSertypeManager::GetInstance()->GetTopic(c_participant, type_name_str);
    if (!sertype) {
        LOG_ERROR_WITH_LOCATION() << "not registered type_name." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    auto c_listener_impl =
        listener ? reinterpret_cast<TopicListenerImpl*>(listener->handle_) : nullptr;
    dds_listener_t* c_listener = NULL;
    if (c_listener_impl != nullptr) {
        c_listener = c_listener_impl->CycloneDDSListener();
    }

    dds_qos_t* c_qos = dds_create_qos();
    h_ret = QosConverter::GetInstance()->ConvertTopicQosFromHmwToCyclonedds(qos, c_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert topic qos failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        dds_delete_qos(c_qos);
        return nullptr;
    }

    ddsi_sertype* p = (ddsi_sertype*)sertype;

    dds_entity_t c_topic =
        dds_create_topic_sertype(c_participant, topic_name, &p, c_qos, c_listener, nullptr);
    dds_delete_qos(c_qos);
    if (c_topic < 0) {
        LOG_ERROR_WITH_LOCATION() << "create topic failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    h_topic->handle_ = new HmwTopicImpl(c_topic, c_listener_impl);

    uint32_t c_mask = 0;
    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToCyclonedds(mask, &c_mask);
    StatusMaskConverter::GetInstance()->FilterTopicStatusMask(&c_mask);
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
        LOG_ERROR_WITH_LOCATION() << "delete topic failed." << LOG_ENDL;
        return h_ret;
    }
    delete topic_impl;
    hmw_topic_free(topic);
    return HMW_RETCODE_OK;
}