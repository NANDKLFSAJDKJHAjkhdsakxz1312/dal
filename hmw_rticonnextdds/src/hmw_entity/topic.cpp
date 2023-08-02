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
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"
#include "hmw_rticonnextdds/converter/StatusMaskConverter.hpp"
#include "hmw_rticonnextdds/converter/QosConverter.hpp"
#include "hmw_rticonnextdds/converter/RetTypeConverter.hpp"
#include "hmw_rticonnextdds/listener_impl/TopicListenerImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/type_support/RtiTypeSupportImpl.hpp"

#include "hmw_utils/StrHelper.hpp"
#include "hmw_utils/MsgLibLoader.hpp"

#include "rmw_connextdds/dds_api.hpp"

#include "hmw/subscriber.h"

typedef const char*(rti_get_type_name_impl)();
typedef DDS_ReturnCode_t(rti_register_type_impl)(DDSDomainParticipant*, const char*);
typedef DDS_ReturnCode_t(rti_unregister_type_impl)(DDSDomainParticipant*, const char*);
struct Rti_TypeSupport_Impl_S
{
    rti_get_type_name_impl* rti_get_type_name_ = nullptr;
    rti_register_type_impl* rti_register_type_ = nullptr;
    rti_unregister_type_impl* rti_unregister_type_ = nullptr;
};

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

    RMW_Connext_MessageTypeSupport* cxtMsgTs = new RMW_Connext_MessageTypeSupport(
        RMW_CONNEXT_MESSAGE_USERDATA, ts_handles, nullptr, nullptr);

    RtiTypeSupportImpl* tsImpl = new RtiTypeSupportImpl();
    tsImpl->tsHandles_ = ts_handles;
    tsImpl->cxtMsgTs_ = cxtMsgTs;

    auto ts = hmw_type_support_allocate();
    ts->handle_ = tsImpl;
    ts->type_name_ = hmw_strdup(cxtMsgTs->type_name());

    MsgLibLoader::typeSupportMap_[ts->type_name_] = tsImpl;

    return ts;
}

void hmw_delete_type_support(hmw_type_support_t* ts)
{
    if (ts == nullptr || ts->handle_ == nullptr)
        return;

    RtiTypeSupportImpl* tsImpl = reinterpret_cast<RtiTypeSupportImpl*>(ts->handle_);
    if (tsImpl->cxtMsgTs_) {
        delete tsImpl->cxtMsgTs_;
        tsImpl->cxtMsgTs_ = nullptr;
    }
    hmw_strfree(ts->type_name_);
    hmw_type_support_free(ts);
}

const char* hmw_type_support_get_type_name(hmw_type_support_t* ts)
{
    if (ts == nullptr || ts->handle_ == nullptr)
        return nullptr;

    RtiTypeSupportImpl* tsImpl = reinterpret_cast<RtiTypeSupportImpl*>(ts->handle_);
    return tsImpl->cxtMsgTs_->type_name();
}

hmw_ret_t hmw_type_support_register_type(hmw_type_support_t* ts,
                                         hmw_domain_participant_t* participant,
                                         const char* type_name)
{
    if (!ts || !ts->handle_ || !participant)
        return HMW_RETCODE_BAD_PARAMETER;

    if (!type_name || strlen(type_name) == 0)
        return HMW_RETCODE_BAD_PARAMETER;

    DDS_DomainParticipant* r_participant =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
            ->RtiddsDomainParticipant();
    if (!r_participant) {
        LOG_ERROR() << "DomainParticipant is null." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    RtiTypeSupportImpl* tsImpl = reinterpret_cast<RtiTypeSupportImpl*>(ts->handle_);
    if (!tsImpl->tsHandles_) {
        LOG_ERROR() << "TypeSupport handles is null." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    bool ret = RegisterType(r_participant, tsImpl->tsHandles_);

    return ret ? HMW_RETCODE_OK : HMW_RETCODE_ERROR;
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
    auto r_listener_impl = reinterpret_cast<TopicListenerImpl*>(listener->handle_);
    if (r_listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete topic listener because it's entity still exist." << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete r_listener_impl;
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

    auto tsImpl = MsgLibLoader::typeSupportMap_[type_name];
    if (!tsImpl) {
        LOG_ERROR_WITH_LOCATION() << "type support is null." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }
    h_topic->type_support_impl_ = tsImpl;

    DDS_DomainParticipant* r_participant =
        (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
            ->RtiddsDomainParticipant();
    if (!r_participant) {
        LOG_ERROR_WITH_LOCATION() << "rtidds participant is invalid." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    DDS_TopicQos* r_qos = new DDS_TopicQos();
    DDS_DomainParticipant_get_default_topic_qos(r_participant, r_qos);
    h_ret = QosConverter::GetInstance()->ConvertTopicQosFromHmwToRtidds(qos, r_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert topic qos failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    DDS_StatusMask r_mask = DDS_STATUS_MASK_NONE;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToRtidds(mask, &r_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert status mask failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    TopicListenerImpl* r_listener_impl =
        listener ? reinterpret_cast<TopicListenerImpl*>(listener->handle_) : nullptr;

    // auto r_topic =
    //     r_participant->create_topic(topic_name, type_name, *r_qos, r_listener_impl, r_mask);

    DDS_Topic* r_topic =
        DDS_DomainParticipant_create_topic(r_participant,
                                           topic_name,
                                           type_name,
                                           r_qos,
                                           r_listener_impl ? r_listener_impl->getListener() : NULL,
                                           r_mask);

    delete r_qos;
    if (!r_topic) {
        LOG_ERROR_WITH_LOCATION() << "create topic failed." << LOG_ENDL;
        hmw_topic_free(h_topic);
        return nullptr;
    }

    // mj_test
    // DDS_SubscriberQos* r_sub_qos = new DDS_SubscriberQos();
    // r_participant->get_default_subscriber_qos(*r_sub_qos);
    // DDSSubscriber* r_sub = r_participant->create_subscriber(*r_sub_qos, nullptr, r_mask);

    // DDS_DataReaderQos* r_reader_qos = new DDS_DataReaderQos();
    // r_sub->get_default_datareader_qos(*r_reader_qos);

    // auto r_reader = r_sub->create_datareader(r_participant->lookup_topicdescription(topic_name),
    //                                          *r_reader_qos,
    //                                          nullptr,
    //                                          DDS_STATUS_MASK_NONE);
    // if (r_reader) {
    //     std::cout << "111" << std::endl;
    // }

    h_topic->handle_ = new HmwTopicImpl(r_topic, r_listener_impl);

    return h_topic;
}

hmw_ret_t hmw_domain_participant_delete_topic(hmw_domain_participant_t* participant,
                                              hmw_topic_t* topic)
{
    auto participant_impl = reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_);
    auto topic_impl = reinterpret_cast<HmwTopicImpl*>(topic->handle_);
    // participant_impl->RtiddsDomainParticipant()->delete_topic(topic_impl->RtiddsTopic());
    DDS_ReturnCode_t ret = DDS_DomainParticipant_delete_topic(
        participant_impl->RtiddsDomainParticipant(), topic_impl->RtiddsTopic());
    if (ret != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete topic failed." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    delete topic_impl;
    hmw_topic_free(topic);
    return HMW_RETCODE_OK;
}