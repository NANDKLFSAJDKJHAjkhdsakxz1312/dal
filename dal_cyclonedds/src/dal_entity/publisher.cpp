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

#include "dal/allocator.h"
#include "dal/publisher.h"
#include "dal/config_loader.h"
#include "dal_cyclonedds/converter/StatusConverter.hpp"
#include "dal_cyclonedds/converter/StatusMaskConverter.hpp"
#include "dal_cyclonedds/converter/QosConverter.hpp"
#include "dal_cyclonedds/converter/RetTypeConverter.hpp"
#include "dal_cyclonedds/converter/InstanceHandleConverter.hpp"
#include "dal_cyclonedds/converter/GuidConverter.hpp"
#include "dal_cyclonedds/entity_impl/DalDomainParticipantImpl.hpp"
#include "dal_cyclonedds/entity_impl/DalPublisherImpl.hpp"
#include "dal_cyclonedds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_cyclonedds/entity_impl/DalTopicImpl.hpp"
#include "dal_cyclonedds/listener_impl/PublisherListenerImpl.hpp"
#include "dal_cyclonedds/listener_impl/DataWriterListenerImpl.hpp"
#include "dal_cyclonedds/utils/log.hpp"

const dal_instance_handle_t DAL_HANDLE_NIL = {0, 0, 0, 0};

// PUBLISHER
dal_publisher_listener_t*
dal_create_publisher_listener(dal_publisher_listener_callbacks_t callbacks)
{
    dal_publisher_listener_t* listener = dal_publisher_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new PublisherListenerImpl(callbacks);
    if (!listener->handle_) {
        LOG_ERROR() << "PublisherListenerImpl memory allocation failed." << LOG_ENDL;
        dal_publisher_listener_free(listener);
        return nullptr;
    }

    return listener;
}

dal_ret_t dal_delete_publisher_listener(dal_publisher_listener_t* listener)
{
    PublisherListenerImpl* listener_impl =
        reinterpret_cast<PublisherListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete publisher listener because it's entity still exist."
                    << LOG_ENDL;
        return DAL_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    dal_publisher_listener_free(listener);
    return DAL_RETCODE_OK;
}

dal_publisher_t* dal_domain_participant_create_publisher(dal_domain_participant_t* participant,
                                                         dal_publisher_qos_t* qos,
                                                         dal_publisher_listener_t* listener,
                                                         dal_status_mask_t mask)
{
    dal_ret_t h_ret = DAL_RETCODE_OK;
    dal_publisher_t* h_pub = dal_publisher_allocate();
    if (!h_pub) {
        LOG_ERROR_WITH_LOCATION() << "dal publisher allocate failed." << LOG_ENDL;
        return nullptr;
    }

    dds_entity_t c_participant = reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_)
                                     ->CycloneddsDomainParticipant();
    if (c_participant < 0) {
        LOG_ERROR_WITH_LOCATION() << "cyclone participant is invalid." << LOG_ENDL;
        dal_publisher_free(h_pub);
        return nullptr;
    }

    PublisherListenerImpl* c_listener_impl =
        listener ? reinterpret_cast<PublisherListenerImpl*>(listener->handle_) : nullptr;
    dds_listener_t* c_listener = NULL;
    if (c_listener_impl != nullptr) {
        c_listener = c_listener_impl->CycloneDDSListener();
    }

    dds_qos_t* c_qos = dds_create_qos();
    h_ret = QosConverter::GetInstance()->ConvertPublisherQosFromDalToCyclonedds(qos, c_qos);
    if (DAL_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert publisher qos failed." << LOG_ENDL;
        dal_publisher_free(h_pub);
        dds_delete_qos(c_qos);
        return nullptr;
    }

    dds_entity_t c_pub = dds_create_publisher(c_participant, c_qos, c_listener);
    dds_delete_qos(c_qos);
    if (c_pub < 0) {
        LOG_ERROR_WITH_LOCATION() << "create publisher failed." << LOG_ENDL;
        dal_publisher_free(h_pub);
        return nullptr;
    }

    h_pub->handle_ = new DalPublisherImpl(c_pub, c_listener_impl);

    uint32_t c_mask = 0;
    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToCyclonedds(mask, &c_mask);
    StatusMaskConverter::GetInstance()->FilterPublisherStatusMask(&c_mask);
    if (dds_set_status_mask(c_pub, c_mask) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "set publisher status mask failed." << LOG_ENDL;
        return h_pub;
    }

    return h_pub;
}

dal_ret_t dal_domain_participant_delete_publisher(dal_domain_participant_t* participant,
                                                  dal_publisher_t* pub)
{
    auto pub_impl = reinterpret_cast<DalPublisherImpl*>(pub->handle_);
    dds_entity_t c_pub = pub_impl->CycloneddsPublisher();
    dds_return_t c_ret = dds_delete(c_pub);
    dal_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromCycloneddsToDal(c_ret);
    if (h_ret != DAL_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return h_ret;
    }

    delete pub_impl;
    dal_publisher_free(pub);
    return DAL_RETCODE_OK;
}

// DATAWRITER
dal_datawriter_listener_t*
dal_create_datawriter_listener(dal_datawriter_listener_callbacks_t callbacks)
{
    dal_datawriter_listener_t* listener = dal_datawriter_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new DataWriterListenerImpl(callbacks);
    if (!listener->handle_) {
        LOG_ERROR() << "DataWriterListenerImpl memory allocation failed." << LOG_ENDL;
        dal_datawriter_listener_free(listener);
        return nullptr;
    }

    return listener;
}

dal_ret_t dal_delete_datawriter_listener(dal_datawriter_listener_t* listener)
{
    DataWriterListenerImpl* listener_impl =
        reinterpret_cast<DataWriterListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete datawriter listener because it's entity still exist."
                    << LOG_ENDL;
        return DAL_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    dal_datawriter_listener_free(listener);
    return DAL_RETCODE_OK;
}

dal_datawriter_t* dal_publisher_create_datawriter(dal_publisher_t* pub,
                                                  dal_topic_t* topic,
                                                  dal_datawriter_qos_t* qos,
                                                  dal_datawriter_listener_t* listener,
                                                  dal_status_mask_t mask)
{
    dal_ret_t h_ret = DAL_RETCODE_OK;
    dal_datawriter_t* h_writer = dal_datawriter_allocate();
    if (!h_writer) {
        LOG_ERROR_WITH_LOCATION() << "dal datawriter allocate failed." << LOG_ENDL;
        return nullptr;
    }

    if (!topic || !topic->handle_) {
        LOG_ERROR_WITH_LOCATION() << "topic is nullptr." << LOG_ENDL;
        dal_datawriter_free(h_writer);
        return nullptr;
    }

    dds_entity_t c_pub = reinterpret_cast<DalPublisherImpl*>(pub->handle_)->CycloneddsPublisher();
    if (c_pub < 0) {
        LOG_ERROR_WITH_LOCATION() << "cyclone participant is invalid." << LOG_ENDL;
        dal_datawriter_free(h_writer);
        return nullptr;
    }

    DataWriterListenerImpl* c_listener_impl =
        listener ? reinterpret_cast<DataWriterListenerImpl*>(listener->handle_) : nullptr;
    dds_listener_t* c_listener = NULL;
    if (c_listener_impl != nullptr) {
        c_listener = c_listener_impl->CycloneDDSListener();
    }

    dds_entity_t c_topic = reinterpret_cast<DalTopicImpl*>(topic->handle_)->CycloneddsTopic();
    if (c_topic < 0) {
        LOG_ERROR_WITH_LOCATION() << "cyclone topic is invalid." << LOG_ENDL;
        dal_datawriter_free(h_writer);
        return nullptr;
    }

    dds_qos_t* c_qos = dds_create_qos();
    h_ret = QosConverter::GetInstance()->ConvertDataWriterQosFromDalToCyclonedds(qos, c_qos);
    if (DAL_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datawriter qos failed." << LOG_ENDL;
        dal_datawriter_free(h_writer);
        dds_delete_qos(c_qos);
        return nullptr;
    }

    dds_entity_t c_writer = dds_create_writer(c_pub, c_topic, c_qos, c_listener);
    dds_delete_qos(c_qos);
    if (c_writer < 0) {
        LOG_ERROR_WITH_LOCATION() << "create datawriter failed." << LOG_ENDL;
        dal_datawriter_free(h_writer);
        return nullptr;
    }

    h_writer->handle_ = new DalDataWriterImpl(c_writer, c_listener_impl);

    uint32_t c_mask = 0;
    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToCyclonedds(mask, &c_mask);
    StatusMaskConverter::GetInstance()->FilterDataWriterStatusMask(&c_mask);
    if (dds_set_status_mask(c_writer, c_mask) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "set datawriter status mask failed." << LOG_ENDL;
        return h_writer;
    }

    return h_writer;
}

dal_ret_t dal_publisher_delete_datawriter(dal_publisher_t* pub, dal_datawriter_t* writer)
{
    auto writer_impl = reinterpret_cast<DalDataWriterImpl*>(writer->handle_);
    dds_entity_t c_writer = writer_impl->CycloneddsDataWriter();
    dds_return_t c_ret = dds_delete(c_writer);
    dal_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromCycloneddsToDal(c_ret);
    if (h_ret != DAL_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete datawriter failed." << LOG_ENDL;
        return h_ret;
    }

    delete writer_impl;
    dal_datawriter_free(writer);
    return DAL_RETCODE_OK;
}

dal_ret_t dal_datawriter_write(dal_datawriter_t* writer,
                               dal_data data,
                               dal_instance_handle_t handle = DAL_HANDLE_NIL)
{
    dds_instance_handle_t c_handle;
    dal_ret_t h_ret =
        InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromDalToCyclonedds(&handle,
                                                                                         &c_handle);
    if (DAL_RETCODE_OK != h_ret)
        return h_ret;

    dds_entity_t c_writer =
        reinterpret_cast<DalDataWriterImpl*>(writer->handle_)->CycloneddsDataWriter();
    if (DDS_RETCODE_OK != dds_write(c_writer, data)) {
        return DAL_RETCODE_ERROR;
    }
    return DAL_RETCODE_OK;
}

dal_guid_t dal_datawriter_get_guid(dal_datawriter_t* writer)
{
    dal_guid_t h_guid = {0};
    dds_entity_t c_writer =
        reinterpret_cast<DalDataWriterImpl*>(writer->handle_)->CycloneddsDataWriter();
    dds_guid_t c_guid;
    if (dds_get_guid(c_writer, &c_guid) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "get guid by entity failed." << LOG_ENDL;
        return h_guid;
    }
    ddsi_guid_t c_guid_s;
    memcpy(&c_guid_s, &c_guid, sizeof(dds_guid_t));
    GuidConverter::GetInstance()->ConvertGuidFromCycloneddsToDal(&c_guid_s, &h_guid);
    return h_guid;
}
