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
#include "hmw_cyclonedds/converter/StatusConverter.hpp"
#include "hmw_cyclonedds/converter/StatusMaskConverter.hpp"
#include "hmw_cyclonedds/converter/QosConverter.hpp"
#include "hmw_cyclonedds/converter/RetTypeConverter.hpp"
#include "hmw_cyclonedds/converter/DataConverter.hpp"
#include "hmw_cyclonedds/converter/InstanceHandleConverter.hpp"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"
#include "hmw_cyclonedds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwPublisherImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_cyclonedds/listener_impl/PublisherListenerImpl.hpp"
#include "hmw_cyclonedds/listener_impl/DataWriterListenerImpl.hpp"
#include "hmw_cyclonedds/utils/log.hpp"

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

    dds_entity_t c_participant = reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
                                    ->CycloneddsDomainParticipant();
    if (c_participant < 0) {
        LOG_ERROR_WITH_LOCATION() << "cyclone participant is invalid." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    PublisherListenerImpl* c_listener_impl =
        listener ? reinterpret_cast<PublisherListenerImpl*>(listener->handle_) : nullptr;
    dds_listener_t *c_listener = NULL;
    if (c_listener_impl != nullptr) {
        c_listener = c_listener_impl->CycloneDDSListener();
    }

    dds_qos_t *c_qos = dds_create_qos();
    h_ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToCyclonedds(qos, c_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert publisher qos failed." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        dds_delete_qos(c_qos);
        return nullptr;
    }

    dds_entity_t c_pub = dds_create_publisher(c_participant, c_qos, c_listener);
    dds_delete_qos(c_qos);
    if (c_pub < 0) {
        LOG_ERROR_WITH_LOCATION() << "create publisher failed." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    h_pub->handle_ = new HmwPublisherImpl(c_pub, c_listener_impl);

    uint32_t c_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToCyclonedds(mask, &c_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert publisher statusmask failed." << LOG_ENDL;
        return h_pub;
    }
    if (c_mask == 0u) {
        c_mask = CYCLONE_PUBLISHER_STATUS_MASK;
    }
    if (dds_set_status_mask(c_pub, c_mask) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "set publisher status mask failed." << LOG_ENDL;
        return h_pub;
    }

    return h_pub;
}

hmw_ret_t hmw_domain_participant_delete_publisher(hmw_domain_participant_t* participant,
                                                  hmw_publisher_t* pub)
{
    auto pub_impl = reinterpret_cast<HmwPublisherImpl*>(pub->handle_);
    dds_entity_t c_pub = pub_impl->CycloneddsPublisher();
    dds_return_t c_ret = dds_delete(c_pub);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromCycloneddsToHmw(c_ret);
    if (h_ret != HMW_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return h_ret;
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

    dds_entity_t c_pub = reinterpret_cast<HmwPublisherImpl*>(pub->handle_)->CycloneddsPublisher();
    if (c_pub < 0) {
        LOG_ERROR_WITH_LOCATION() << "cyclone participant is invalid." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    DataWriterListenerImpl* c_listener_impl =
        listener ? reinterpret_cast<DataWriterListenerImpl*>(listener->handle_) : nullptr;
    dds_listener_t *c_listener = NULL;
    if (c_listener_impl != nullptr) {
        c_listener = c_listener_impl->CycloneDDSListener();
    }

    dds_entity_t c_topic = reinterpret_cast<HmwTopicImpl*>(topic->handle_)->CycloneddsTopic();
    if (c_topic < 0) {
        LOG_ERROR_WITH_LOCATION() << "cyclone topic is invalid." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    dds_qos_t *c_qos = dds_create_qos();
    h_ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToCyclonedds(qos, c_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datawriter qos failed." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        dds_delete_qos(c_qos);
        return nullptr;
    }

    dds_entity_t c_writer = dds_create_writer(c_pub, c_topic, c_qos, c_listener);
    dds_delete_qos(c_qos);
    if (c_writer < 0) {
        LOG_ERROR_WITH_LOCATION() << "create datawriter failed." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    h_writer->handle_ = new HmwDataWriterImpl(c_writer, c_listener_impl);

    uint32_t c_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToCyclonedds(mask, &c_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datawriter statusmask failed." << LOG_ENDL;
        return h_writer;
    }
    if (c_mask == 0u) {
        c_mask = CYCLONE_WRITER_STATUS_MASK;
    }
    if (dds_set_status_mask(c_writer, c_mask) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "set datawriter status mask failed." << LOG_ENDL;
        return h_writer;
    }

    return h_writer;
}

hmw_ret_t hmw_publisher_delete_datawriter(hmw_publisher_t* pub, hmw_datawriter_t* writer)
{
    auto writer_impl = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_);
    dds_entity_t c_writer = writer_impl->CycloneddsDataWriter();
    dds_return_t c_ret = dds_delete(c_writer);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromCycloneddsToHmw(c_ret);
    if (h_ret != HMW_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete datawriter failed." << LOG_ENDL;
        return h_ret;
    }

    delete writer_impl;
    hmw_datawriter_free(writer);
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_datawriter_write(hmw_datawriter_t* writer,
                               hmw_data data,
                               hmw_instance_handle_t handle = HMW_HANDLE_NIL)
{
    dds_instance_handle_t c_handle;
    hmw_ret_t h_ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromHmwToCyclonedds(
        &handle, &c_handle);
    if (HMW_RETCODE_OK != h_ret)
        return h_ret;

    void* c_data = nullptr;
    DataConverter::GetInstance()->ConvertDataFromHmwToCyclonedds(data, &c_data);
    dds_entity_t c_writer = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)->CycloneddsDataWriter();
    if (DDS_RETCODE_OK != dds_write(c_writer, c_data)) {
        return HMW_RETCODE_ERROR;
    }
    return HMW_RETCODE_OK;
}

hmw_guid_t hmw_datawriter_get_guid(hmw_datawriter_t* writer)
{
    hmw_guid_t h_guid = {0};
    dds_entity_t c_writer = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)->CycloneddsDataWriter();
    dds_guid_t c_guid;
    if (dds_get_guid(c_writer, &c_guid) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "get gudi by entity failed." << LOG_ENDL;
        return h_guid;
    }
    ddsi_guid_t c_guid_s;
    memcpy(&c_guid_s, &c_guid, sizeof(dds_guid_t));
    GuidConverter::GetInstance()->ConvertGuidFromCycloneddsToHmw(&c_guid_s, &h_guid);
    return h_guid;
}
