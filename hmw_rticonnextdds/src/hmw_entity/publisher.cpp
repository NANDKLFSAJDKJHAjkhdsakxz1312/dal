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
#include "hmw/publisher.h"
#include "hmw/config_loader.h"
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"
#include "hmw_rticonnextdds/converter/StatusMaskConverter.hpp"
#include "hmw_rticonnextdds/converter/QosConverter.hpp"
#include "hmw_rticonnextdds/converter/RetTypeConverter.hpp"
#include "hmw_rticonnextdds/converter/DataConverter.hpp"
#include "hmw_rticonnextdds/converter/InstanceHandleConverter.hpp"
#include "hmw_rticonnextdds/converter/GuidConverter.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwPublisherImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_rticonnextdds/listener_impl/PublisherListenerImpl.hpp"
#include "hmw_rticonnextdds/listener_impl/DataWriterListenerImpl.hpp"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/type_support/RtiTypeSupportImpl.hpp"

const hmw_instance_handle_t HMW_HANDLE_NIL = {0, 0, 0, 0};

// PUBLISHER
hmw_publisher_listener_t*
hmw_create_publisher_listener(hmw_publisher_listener_callbacks_t callbacks)
{
    hmw_publisher_listener_t* listener = hmw_publisher_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new PublisherListenerImpl(callbacks);
    if (!listener->handle_) {
        LOG_ERROR() << "PublisherListenerImpl memory allocation failed." << LOG_ENDL;
        hmw_publisher_listener_free(listener);
        return nullptr;
    }

    return listener;
}

hmw_ret_t hmw_delete_publisher_listener(hmw_publisher_listener_t* listener)
{
    PublisherListenerImpl* listener_impl =
        reinterpret_cast<PublisherListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete publisher listener because it's entity still exist."
                    << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    hmw_publisher_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_publisher_t* hmw_domain_participant_create_publisher(hmw_domain_participant_t* participant,
                                                         hmw_publisher_qos_t* qos,
                                                         hmw_publisher_listener_t* listener,
                                                         hmw_status_mask_t mask)
{
    hmw_ret_t h_ret = HMW_RETCODE_OK;
    hmw_publisher_t* h_pub = hmw_publisher_allocate();
    if (!h_pub) {
        LOG_ERROR_WITH_LOCATION() << "hmw publisher allocate failed." << LOG_ENDL;
        return nullptr;
    }

    DDS_DomainParticipant* r_participant =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
            ->RtiddsDomainParticipant();
    if (r_participant < 0) {
        LOG_ERROR_WITH_LOCATION() << "rtidds participant is invalid." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    DDS_PublisherQos* r_qos = new DDS_PublisherQos();
    DDS_DomainParticipant_get_default_publisher_qos(r_participant, r_qos);
    h_ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToRtidds(qos, r_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert publisher qos failed." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    DDS_StatusMask c_mask = DDS_STATUS_MASK_NONE;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToRtidds(mask, &c_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert ststu mask failed." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    PublisherListenerImpl* r_listener_impl =
        listener ? reinterpret_cast<PublisherListenerImpl*>(listener->handle_) : nullptr;

    // DDS_Publisher* r_pub = r_participant->create_publisher(*r_qos, r_listener_impl, c_mask);
    DDS_Publisher* r_pub = DDS_DomainParticipant_create_publisher(
        r_participant, r_qos, r_listener_impl ? r_listener_impl->getListener() : NULL, c_mask);

    delete r_qos;
    if (!r_pub) {
        LOG_ERROR_WITH_LOCATION() << "create publisher failed." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    h_pub->handle_ = new HmwPublisherImpl(r_pub, r_listener_impl);

    return h_pub;
}

hmw_ret_t hmw_domain_participant_delete_publisher(hmw_domain_participant_t* participant,
                                                  hmw_publisher_t* pub)
{
    auto participant_impl = reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_);
    auto pub_impl = reinterpret_cast<HmwPublisherImpl*>(pub->handle_);
    // participant_impl->RtiddsDomainParticipant()->delete_publisher(pub_impl->RtiddsPublisher());

    DDS_ReturnCode_t ret = DDS_DomainParticipant_delete_publisher(
        participant_impl->RtiddsDomainParticipant(), pub_impl->RtiddsPublisher());
    if (ret != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    delete pub_impl;
    hmw_publisher_free(pub);
    return HMW_RETCODE_OK;
}

// DATAWRITER
hmw_datawriter_listener_t*
hmw_create_datawriter_listener(hmw_datawriter_listener_callbacks_t callbacks)
{
    hmw_datawriter_listener_t* listener = hmw_datawriter_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new DataWriterListenerImpl(callbacks);
    if (!listener->handle_) {
        LOG_ERROR() << "DataWriterListenerImpl memory allocation failed." << LOG_ENDL;
        hmw_datawriter_listener_free(listener);
        return nullptr;
    }

    return listener;
}

hmw_ret_t hmw_delete_datawriter_listener(hmw_datawriter_listener_t* listener)
{
    DataWriterListenerImpl* listener_impl =
        reinterpret_cast<DataWriterListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete datawriter listener because it's entity still exist."
                    << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    hmw_datawriter_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_datawriter_t* hmw_publisher_create_datawriter(hmw_publisher_t* pub,
                                                  hmw_topic_t* topic,
                                                  hmw_datawriter_qos_t* qos,
                                                  hmw_datawriter_listener_t* listener,
                                                  hmw_status_mask_t mask)
{
    hmw_ret_t h_ret = HMW_RETCODE_OK;
    hmw_datawriter_t* h_writer = hmw_datawriter_allocate();
    if (!h_writer) {
        LOG_ERROR_WITH_LOCATION() << "hmw datawriter allocate failed." << LOG_ENDL;
        return nullptr;
    }

    DDS_Publisher* r_pub = reinterpret_cast<HmwPublisherImpl*>(pub->handle_)->RtiddsPublisher();
    if (!r_pub) {
        LOG_ERROR_WITH_LOCATION() << "rtidds participant is invalid." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    if (!topic || !topic->handle_) {
        LOG_ERROR_WITH_LOCATION() << "topic is invalid." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }
    if (!topic->type_support_impl_) {
        LOG_ERROR_WITH_LOCATION() << "topic type support is invalid." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }
    h_writer->type_support_impl_ = topic->type_support_impl_;

    DDS_Topic* r_topic = reinterpret_cast<HmwTopicImpl*>(topic->handle_)->RtiddsTopic();
    if (!r_topic) {
        LOG_ERROR_WITH_LOCATION() << "rtidds topic is invalid." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    DDS_DataWriterQos* r_qos = new DDS_DataWriterQos();
    DDS_Publisher_get_default_datawriter_qos(r_pub, r_qos);
    h_ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToRtidds(qos, r_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datawriter qos failed." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    DataWriterListenerImpl* r_listener_impl =
        listener ? reinterpret_cast<DataWriterListenerImpl*>(listener->handle_) : nullptr;

    DDS_StatusMask r_mask = DDS_STATUS_MASK_NONE;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToRtidds(mask, &r_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert status mask failed." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }
    // Rti_T_DataWriter* r_writer =
    //     (Rti_T_DataWriter*)(r_pub->create_datawriter(r_topic, *r_qos, r_listener_impl, r_mask));
    DDS_DataWriter* r_writer = DDS_Publisher_create_datawriter(
        r_pub, r_topic, r_qos, r_listener_impl ? r_listener_impl->getListener() : NULL, r_mask);
    delete r_qos;
    if (!r_writer) {
        LOG_ERROR_WITH_LOCATION() << "create datawriter failed." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    h_writer->handle_ = new HmwDataWriterImpl(r_writer, r_listener_impl);

    return h_writer;
}

hmw_ret_t hmw_publisher_delete_datawriter(hmw_publisher_t* pub, hmw_datawriter_t* writer)
{
    auto pub_impl = reinterpret_cast<HmwPublisherImpl*>(pub->handle_);
    auto writer_impl = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_);
    // pub_impl->RtiddsPublisher()->delete_datawriter(writer_impl->RtiddsDataWriter());

    DDS_ReturnCode_t ret = DDS_Publisher_delete_datawriter(pub_impl->RtiddsPublisher(),
                                                           writer_impl->RtiddsDataWriter());
    if (DDS_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "delete datawriter failed." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    delete writer_impl;
    hmw_datawriter_free(writer);
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_datawriter_write(hmw_datawriter_t* writer,
                               hmw_data data,
                               hmw_instance_handle_t handle = HMW_HANDLE_NIL)
{
    DDS_InstanceHandle_t r_handle;
    hmw_ret_t h_ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromHmwToRtidds(
        &handle, &r_handle);
    if (HMW_RETCODE_OK != h_ret)
        return h_ret;

    DDS_DataWriter* r_writer =
        reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)->RtiddsDataWriter();

    const RtiTypeSupportImpl* tsImpl =
        reinterpret_cast<const RtiTypeSupportImpl*>(writer->type_support_impl_);
    RMW_Connext_MessageTypeSupport* ts = tsImpl->cxtMsgTs_;
    // {0，0，0，0} is bad.
    r_handle = DDS_HANDLE_NIL;
    RMW_Connext_Message user_msg;
    if (RMW_RET_OK != RMW_Connext_Message_initialize(&user_msg, ts, 0)) {
        LOG_ERROR_WITH_LOCATION() << "RMW_Connext_Message_initialize failed." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    user_msg.user_data = data;
    user_msg.serialized = false;
    if (DDS_DataWriter_write_untypedI(r_writer, &user_msg, &r_handle) != DDS_RETCODE_OK) {
        return HMW_RETCODE_ERROR;
    }
    return HMW_RETCODE_OK;
}

hmw_guid_t hmw_datawriter_get_guid(hmw_datawriter_t* writer)
{
    hmw_guid_t h_guid = {0};
    DDS_GUID_t r_guid;
    DDS_InstanceHandle_t r_ins_handle;

    DDS_DataWriter* r_writer =
        reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)->RtiddsDataWriter();

    r_ins_handle = DDS_Entity_get_instance_handle(DDS_DomainParticipant_as_entity(r_writer));

    memcpy(r_guid.value, r_ins_handle.keyHash.value, DDS_GUID_LENGTH);
    GuidConverter::GetInstance()->ConvertGuidFromRtiddsToHmw(&r_guid, &h_guid);
    return h_guid;
}
