/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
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

using namespace dds::domain;
using namespace dds::pub;
using namespace DDS;

const hmw_instance_handle_t HMW_HANDLE_NIL = {0, 0, 0, 0};

// PUBLISHER
hmw_publisher_listener_t*
hmw_create_publisher_listener(hmw_publisher_listener_callbacks_t callbacks)
{
    hmw_publisher_listener_t* listener = hmw_publisher_listener_allocate();
    listener->handle_ = new PublisherListenerImpl(callbacks);
    if (!listener->handle_)
        LOG_ERROR() << "PublisherListenerImpl memory allocation failed."
                    << LOG_ENDL;
    return listener;
}

hmw_ret_t hmw_delete_publisher_listener(hmw_publisher_listener_t* listener)
{
    PublisherListenerImpl* listener_impl =
        reinterpret_cast<PublisherListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count.Get() > 0) {
        LOG_ERROR() << "can't delete publisher listener because it's entity "
                       "still exist."
                    << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    hmw_publisher_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_publisher_t*
hmw_domain_participant_create_publisher(hmw_domain_participant_t* participant,
                                        hmw_publisher_qos_t* qos,
                                        hmw_publisher_listener_t* listener,
                                        hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_publisher_t* publisher = hmw_publisher_allocate();

    GsPublisherQosPtr g_qos = std::make_shared<PublisherQos>();
    ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToGsdds(
        qos, g_qos);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION()
            << "convert publisher qos failed." << LOG_ENDL;
        return nullptr;
    }

    DDS::StatusMask gStatusMask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToGsdds(
        mask, &gStatusMask);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION()
            << "convert publisher statusmask failed." << LOG_ENDL;
        return nullptr;
    }

    PublisherListenerImpl* gListener =
        listener ? reinterpret_cast<PublisherListenerImpl*>(listener->handle_) :
                   nullptr;

    auto g_participant =
        (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
            ->GsddsDomainParticipant();
    auto fPub = g_participant->create_publisher(*g_qos, gListener, gStatusMask);
    if (fPub) {
        publisher->handle_ = new HmwPublisherImpl(fPub, gListener);
        if (!publisher->handle_)
            LOG_ERROR() << "HmwPublisherImpl memory allocation failed."
                        << LOG_ENDL;
    }

    return publisher;
}

hmw_ret_t
hmw_domain_participant_delete_publisher(hmw_domain_participant_t* participant,
                                        hmw_publisher_t* pub)
{
    auto g_participant =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
            ->GsddsDomainParticipant();
    auto pub_impl = reinterpret_cast<HmwPublisherImpl*>(pub->handle_);
    auto fPub = pub_impl->GsddsPublisher();
    auto g_ret = g_participant->delete_publisher(fPub);
    hmw_ret_t hret =
        RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
    if (HMW_RETCODE_OK != hret) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return hret;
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
    listener->handle_ = new DataWriterListenerImpl(callbacks);
    if (!listener->handle_)
        LOG_ERROR() << "DataWriterListenerImpl memory allocation failed."
                    << LOG_ENDL;
    return listener;
}

hmw_ret_t hmw_delete_datawriter_listener(hmw_datawriter_listener_t* listener)
{
    DataWriterListenerImpl* listener_impl =
        reinterpret_cast<DataWriterListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count.Get() > 0) {
        LOG_ERROR() << "can't delete datawriter listener because it's entity "
                       "still exist."
                    << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    hmw_datawriter_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_datawriter_t*
hmw_publisher_create_datawriter(hmw_publisher_t* pub,
                                hmw_topic_t* topic,
                                hmw_datawriter_qos_t* qos,
                                hmw_datawriter_listener_t* listener,
                                hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_datawriter_t* datawriter = hmw_datawriter_allocate();

    GsWriterQosPtr g_qos = std::make_shared<DataWriterQos>();
    ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToGsdds(qos, g_qos);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION()
            << "convert datawriter qos failed." << LOG_ENDL;
        return nullptr;
    }

    DDS::StatusMask gStatusMask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToGsdds(
        mask, &gStatusMask);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION()
            << "convert datawriter statusmask failed." << LOG_ENDL;
        return nullptr;
    }

    DataWriterListenerImpl* gListener =
        listener ?
            reinterpret_cast<DataWriterListenerImpl*>(listener->handle_) :
            nullptr;

    auto g_topic =
        reinterpret_cast<HmwTopicImpl*>(topic->handle_)->GsddsTopic();
    auto fPub =
        reinterpret_cast<HmwPublisherImpl*>(pub->handle_)->GsddsPublisher();
    auto fWriter =
        fPub->create_datawriter(g_topic, *g_qos, gListener, gStatusMask);
    if (fWriter) {
        datawriter->handle_ = new HmwDataWriterImpl(fWriter, gListener);
        if (!datawriter->handle_)
            LOG_ERROR() << "HmwDataWriterImpl memory allocation failed."
                        << LOG_ENDL;
    }

    return datawriter;
}

hmw_ret_t hmw_publisher_delete_datawriter(hmw_publisher_t* pub,
                                          hmw_datawriter_t* writer)
{
    auto writer_impl = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_);
    auto fWriter = writer_impl->GsddsDataWriter();
    auto fPub =
        reinterpret_cast<HmwPublisherImpl*>(pub->handle_)->GsddsPublisher();

    auto g_ret = fPub->delete_datawriter(fWriter);
    hmw_ret_t hret =
        RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
    if (HMW_RETCODE_OK != hret) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return hret;
    }

    delete writer_impl;
    hmw_datawriter_free(writer);
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_datawriter_write(hmw_datawriter_t* writer,
                               Data data,
                               hmw_instance_handle_t handle = HMW_HANDLE_NIL)
{
    DDS::InstanceHandle_t f_handle;
    auto g_ret = HMW_RETCODE_OK;
    hmw_ret_t hret =
        InstanceHandleConverter::GetInstance()
            ->ConvertInstanceHandleFromHmwToGsdds(&handle, &f_handle);
    if (HMW_RETCODE_OK != hret)
        return hret;

    void* g_data =
        DataConverter::GetInstance()->ConvertDataFromHmwToGsdds(data);
    auto fWriter = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)
                        ->GsddsDataWriter();
    if (!fWriter->write(g_data, f_handle)) {
        g_ret = HMW_RETCODE_ERROR;
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
}

hmw_guid_t hmw_datawriter_get_guid(hmw_datawriter_t* writer)
{
    auto fWriter = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)
                        ->GsddsDataWriter();
    // auto g_guid = fWriter->guid;
    auto g_guid = gstone::core::GUID(); // mock
    return GuidConverter::GetInstance()->ConvertGuidFromGsddsToHmw(g_guid);
}
