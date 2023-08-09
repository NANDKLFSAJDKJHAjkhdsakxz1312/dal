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
#include "dal_greenstonedds/converter/StatusConverter.hpp"
#include "dal_greenstonedds/converter/StatusMaskConverter.hpp"
#include "dal_greenstonedds/converter/QosConverter.hpp"
#include "dal_greenstonedds/converter/RetTypeConverter.hpp"
#include "dal_greenstonedds/converter/DataConverter.hpp"
#include "dal_greenstonedds/converter/InstanceHandleConverter.hpp"
#include "dal_greenstonedds/converter/GuidConverter.hpp"
#include "dal_greenstonedds/entity_impl/DalDomainParticipantImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalPublisherImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalTopicImpl.hpp"
#include "dal_greenstonedds/listener_impl/PublisherListenerImpl.hpp"
#include "dal_greenstonedds/listener_impl/DataWriterListenerImpl.hpp"
#include "dal_greenstonedds/utils/log.hpp"
#include "dal_greenstonedds/dal/GsddsConfigLoaderInfo.hpp"

using namespace dds::domain;
using namespace dds::pub;
using namespace DDS;

const dal_instance_handle_t DAL_HANDLE_NIL = {0, 0, 0, 0};

extern GsddsConfigLoaderInfo gs_conf;

// PUBLISHER
dal_publisher_listener_t*
dal_create_publisher_listener(dal_publisher_listener_callbacks_t callbacks)
{
    dal_publisher_listener_t* listener = dal_publisher_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new PublisherListenerImpl(callbacks);
    if (!listener->handle_)
        LOG_ERROR() << "PublisherListenerImpl memory allocation failed." << LOG_ENDL;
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
    dal_ret_t d_ret = DAL_RETCODE_OK;
    dal_publisher_t* d_pub = dal_publisher_allocate();
    if (!d_pub) {
        LOG_ERROR_WITH_LOCATION() << "dal publisher allocate failed." << LOG_ENDL;
        return nullptr;
    }

    GsPublisherQosPtr g_qos = std::make_shared<PublisherQos>();
    if (gs_conf.publisher_qos) {
        g_qos = gs_conf.publisher_qos;
    }

    d_ret = QosConverter::GetInstance()->ConvertPublisherQosFromDalToGsdds(qos, g_qos);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert publisher qos failed." << LOG_ENDL;
        dal_publisher_free(d_pub);
        return nullptr;
    }

    DDS::StatusMask g_mask;
    d_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToGsdds(mask, &g_mask);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert publisher statusmask failed." << LOG_ENDL;
        dal_publisher_free(d_pub);
        return nullptr;
    }

    PublisherListenerImpl* g_listener =
        listener ? reinterpret_cast<PublisherListenerImpl*>(listener->handle_) : nullptr;

    auto g_participant = (reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_))
                             ->GsddsDomainParticipant();
    auto g_pub = g_participant->create_publisher(*g_qos, g_listener, g_mask);
    if (!g_pub) {
        LOG_ERROR_WITH_LOCATION() << "create publisher failed." << LOG_ENDL;
        dal_publisher_free(d_pub);
        return nullptr;
    }

    d_pub->handle_ = new DalPublisherImpl(g_pub, g_listener);
    return d_pub;
}

dal_ret_t dal_domain_participant_delete_publisher(dal_domain_participant_t* participant,
                                                  dal_publisher_t* pub)
{
    auto g_participant =
        reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_)->GsddsDomainParticipant();
    auto pub_impl = reinterpret_cast<DalPublisherImpl*>(pub->handle_);
    auto g_pub = pub_impl->GsddsPublisher();
    auto g_ret = g_participant->delete_publisher(g_pub);
    dal_ret_t d_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToDal(g_ret);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return d_ret;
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
    if (!listener->handle_)
        LOG_ERROR() << "DataWriterListenerImpl memory allocation failed." << LOG_ENDL;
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
    dal_ret_t d_ret = DAL_RETCODE_OK;
    dal_datawriter_t* d_writer = dal_datawriter_allocate();
    if (!d_writer) {
        LOG_ERROR_WITH_LOCATION() << "dal datawriter allocate failed." << LOG_ENDL;
        return nullptr;
    }

    GsWriterQosPtr g_qos = std::make_shared<DataWriterQos>();
    if (gs_conf.writer_qos) {
        g_qos = gs_conf.writer_qos;
    }

    d_ret = QosConverter::GetInstance()->ConvertDataWriterQosFromDalToGsdds(qos, g_qos);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datawriter qos failed." << LOG_ENDL;
        return nullptr;
    }

    DDS::StatusMask g_mask;
    d_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToGsdds(mask, &g_mask);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datawriter statusmask failed." << LOG_ENDL;
        return nullptr;
    }

    DataWriterListenerImpl* g_listener =
        listener ? reinterpret_cast<DataWriterListenerImpl*>(listener->handle_) : nullptr;

    auto g_topic = reinterpret_cast<DalTopicImpl*>(topic->handle_)->GsddsTopic();
    auto g_pub = reinterpret_cast<DalPublisherImpl*>(pub->handle_)->GsddsPublisher();
    auto g_writer = g_pub->create_datawriter(g_topic, *g_qos, g_listener, g_mask);
    if (!g_writer) {
        LOG_ERROR_WITH_LOCATION() << "create datawriter failed." << LOG_ENDL;
        dal_datawriter_free(d_writer);
        return nullptr;
    }

    d_writer->handle_ = new DalDataWriterImpl(g_writer, g_listener);
    return d_writer;
}

dal_ret_t dal_publisher_delete_datawriter(dal_publisher_t* pub, dal_datawriter_t* writer)
{
    auto writer_impl = reinterpret_cast<DalDataWriterImpl*>(writer->handle_);
    auto g_writer = writer_impl->GsddsDataWriter();
    auto g_pub = reinterpret_cast<DalPublisherImpl*>(pub->handle_)->GsddsPublisher();

    auto g_ret = g_pub->delete_datawriter(g_writer);
    dal_ret_t d_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToDal(g_ret);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return d_ret;
    }

    delete writer_impl;
    dal_datawriter_free(writer);
    return DAL_RETCODE_OK;
}

dal_ret_t dal_datawriter_write(dal_datawriter_t* writer,
                               dal_data data,
                               dal_instance_handle_t handle = DAL_HANDLE_NIL)
{
    DDS::InstanceHandle_t g_handle;
    dal_ret_t d_ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromDalToGsdds(
        &handle, &g_handle);
    if (DAL_RETCODE_OK != d_ret)
        return d_ret;

    void* g_data;
    DataConverter::GetInstance()->ConvertDataFromDalToGsdds(data, &g_data);
    auto g_writer = reinterpret_cast<DalDataWriterImpl*>(writer->handle_)->GsddsDataWriter();
    auto g_ret = g_writer->write(g_data, g_handle);
    return RetTypeConverter::GetInstance()->ConvertRetFromGsddsToDal(g_ret);
}

dal_guid_t dal_datawriter_get_guid(dal_datawriter_t* writer)
{
    auto g_writer = reinterpret_cast<DalDataWriterImpl*>(writer->handle_)->GsddsDataWriter();
    auto g_guid = gstone::core::GUID();
    return GuidConverter::GetInstance()->ConvertGuidFromGsddsToDal(g_guid);
}
