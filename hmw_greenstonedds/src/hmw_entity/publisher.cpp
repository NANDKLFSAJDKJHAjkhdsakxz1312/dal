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
#include "hmw_greenstonedds/converter/StatusConverter.hpp"
#include "hmw_greenstonedds/converter/StatusMaskConverter.hpp"
#include "hmw_greenstonedds/converter/QosConverter.hpp"
#include "hmw_greenstonedds/converter/RetTypeConverter.hpp"
#include "hmw_greenstonedds/converter/DataConverter.hpp"
#include "hmw_greenstonedds/converter/InstanceHandleConverter.hpp"
#include "hmw_greenstonedds/converter/GuidConverter.hpp"
#include "hmw_greenstonedds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwPublisherImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_greenstonedds/listener_impl/PublisherListenerImpl.hpp"
#include "hmw_greenstonedds/listener_impl/DataWriterListenerImpl.hpp"
#include "hmw_greenstonedds/utils/log.hpp"
#include "hmw_greenstonedds/hmw/GsddsConfigLoaderInfo.hpp"

using namespace dds::domain;
using namespace dds::pub;
using namespace DDS;

const hmw_instance_handle_t HMW_HANDLE_NIL = {0, 0, 0, 0};

extern GsddsConfigLoaderInfo gs_conf;

// PUBLISHER
hmw_publisher_listener_t*
hmw_create_publisher_listener(hmw_publisher_listener_callbacks_t callbacks)
{
    hmw_publisher_listener_t* listener = hmw_publisher_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new PublisherListenerImpl(callbacks);
    if (!listener->handle_)
        LOG_ERROR() << "PublisherListenerImpl memory allocation failed." << LOG_ENDL;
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

    GsPublisherQosPtr g_qos = std::make_shared<PublisherQos>();
    if (gs_conf.publisher_qos) {
        g_qos = gs_conf.publisher_qos;
    }

    h_ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToGsdds(qos, g_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert publisher qos failed." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    DDS::StatusMask g_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToGsdds(mask, &g_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert publisher statusmask failed." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    PublisherListenerImpl* g_listener =
        listener ? reinterpret_cast<PublisherListenerImpl*>(listener->handle_) : nullptr;

    auto g_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                             ->GsddsDomainParticipant();
    auto g_pub = g_participant->create_publisher(*g_qos, g_listener, g_mask);
    if (!g_pub) {
        LOG_ERROR_WITH_LOCATION() << "create publisher failed." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    h_pub->handle_ = new HmwPublisherImpl(g_pub, g_listener);
    return h_pub;
}

hmw_ret_t hmw_domain_participant_delete_publisher(hmw_domain_participant_t* participant,
                                                  hmw_publisher_t* pub)
{
    auto g_participant =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)->GsddsDomainParticipant();
    auto pub_impl = reinterpret_cast<HmwPublisherImpl*>(pub->handle_);
    auto g_pub = pub_impl->GsddsPublisher();
    auto g_ret = g_participant->delete_publisher(g_pub);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
    if (HMW_RETCODE_OK != h_ret) {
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
    if (!listener->handle_)
        LOG_ERROR() << "DataWriterListenerImpl memory allocation failed." << LOG_ENDL;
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

    GsWriterQosPtr g_qos = std::make_shared<DataWriterQos>();
    if (gs_conf.writer_qos) {
        g_qos = gs_conf.writer_qos;
    }

    h_ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToGsdds(qos, g_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datawriter qos failed." << LOG_ENDL;
        return nullptr;
    }

    DDS::StatusMask g_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToGsdds(mask, &g_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datawriter statusmask failed." << LOG_ENDL;
        return nullptr;
    }

    DataWriterListenerImpl* g_listener =
        listener ? reinterpret_cast<DataWriterListenerImpl*>(listener->handle_) : nullptr;

    auto g_topic = reinterpret_cast<HmwTopicImpl*>(topic->handle_)->GsddsTopic();
    auto g_pub = reinterpret_cast<HmwPublisherImpl*>(pub->handle_)->GsddsPublisher();
    auto g_writer = g_pub->create_datawriter(g_topic, *g_qos, g_listener, g_mask);
    if (!g_writer) {
        LOG_ERROR_WITH_LOCATION() << "create datawriter failed." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    h_writer->handle_ = new HmwDataWriterImpl(g_writer, g_listener);
    return h_writer;
}

hmw_ret_t hmw_publisher_delete_datawriter(hmw_publisher_t* pub, hmw_datawriter_t* writer)
{
    auto writer_impl = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_);
    auto g_writer = writer_impl->GsddsDataWriter();
    auto g_pub = reinterpret_cast<HmwPublisherImpl*>(pub->handle_)->GsddsPublisher();

    auto g_ret = g_pub->delete_datawriter(g_writer);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return h_ret;
    }

    delete writer_impl;
    hmw_datawriter_free(writer);
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_datawriter_write(hmw_datawriter_t* writer,
                               Data data,
                               hmw_instance_handle_t handle = HMW_HANDLE_NIL)
{
    DDS::InstanceHandle_t g_handle;
    auto g_ret = HMW_RETCODE_OK;
    hmw_ret_t h_ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromHmwToGsdds(
        &handle, &g_handle);
    if (HMW_RETCODE_OK != h_ret)
        return h_ret;

    void* g_data = DataConverter::GetInstance()->ConvertDataFromHmwToGsdds(data);
    auto g_writer = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)->GsddsDataWriter();
    if (!g_writer->write(g_data, g_handle)) {
        g_ret = HMW_RETCODE_ERROR;
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
}

hmw_guid_t hmw_datawriter_get_guid(hmw_datawriter_t* writer)
{
    auto g_writer = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)->GsddsDataWriter();
    auto g_guid = gstone::core::GUID();
    return GuidConverter::GetInstance()->ConvertGuidFromGsddsToHmw(g_guid);
}
