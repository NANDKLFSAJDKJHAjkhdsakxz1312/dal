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
#include "hmw/subscriber.h"
#include "hmw_greenstonedds/converter/StatusConverter.hpp"
#include "hmw_greenstonedds/converter/StatusMaskConverter.hpp"
#include "hmw_greenstonedds/converter/RetTypeConverter.hpp"
#include "hmw_greenstonedds/converter/QosConverter.hpp"
#include "hmw_greenstonedds/converter/RetTypeConverter.hpp"
#include "hmw_greenstonedds/converter/DataConverter.hpp"
#include "hmw_greenstonedds/converter/SampleInfoConverter.hpp"
#include "hmw_greenstonedds/converter/GuidConverter.hpp"
#include "hmw_greenstonedds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_greenstonedds/listener_impl/SubscriberListenerImpl.hpp"
#include "hmw_greenstonedds/listener_impl/DataReaderListenerImpl.hpp"
#include "hmw_greenstonedds/utils/log.hpp"
#include "hmw_greenstonedds/hmw/GsddsConfigLoaderInfo.hpp"

using namespace dds::domain;
using namespace dds::sub;
using namespace DDS;

extern GsddsConfigLoaderInfo gs_conf;

// SUBSCRIBER
hmw_subscriber_listener_t*
hmw_create_subscriber_listener(hmw_subscriber_listener_callbacks_t callbacks)
{
    hmw_subscriber_listener_t* listener = hmw_subscriber_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new SubscriberListenerImpl(callbacks);
    if (!listener->handle_)
        LOG_ERROR() << "SubscriberListenerImpl memory allocation failed." << LOG_ENDL;
    return listener;
}

hmw_ret_t hmw_delete_subscriber_listener(hmw_subscriber_listener_t* listener)
{
    SubscriberListenerImpl* listener_impl =
        reinterpret_cast<SubscriberListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete subscriber listener because it's entity still exist."
                    << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    hmw_subscriber_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_subscriber_t* hmw_domain_participant_create_subscriber(hmw_domain_participant_t* participant,
                                                           hmw_subscriber_qos_t* qos,
                                                           hmw_subscriber_listener_t* listener,
                                                           hmw_status_mask_t mask)
{
    hmw_ret_t h_ret = HMW_RETCODE_OK;
    hmw_subscriber_t* h_sub = hmw_subscriber_allocate();
    if (!h_sub) {
        LOG_ERROR_WITH_LOCATION() << "hmw subscriber allocate failed." << LOG_ENDL;
        return nullptr;
    }

    GsSubscriberQosPtr g_qos = std::make_shared<SubscriberQos>();
    if (gs_conf.subscriber_qos) {
        g_qos = gs_conf.subscriber_qos;
    }

    h_ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToGsdds(qos, g_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber qos failed." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    DDS::StatusMask g_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToGsdds(mask, &g_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber statusmask failed." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    SubscriberListenerImpl* g_listener =
        listener ? reinterpret_cast<SubscriberListenerImpl*>(listener->handle_) : nullptr;

    auto g_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                             ->GsddsDomainParticipant();
    auto g_sub = g_participant->create_subscriber(*g_qos, g_listener, g_mask);
    if (!g_sub) {
        LOG_ERROR_WITH_LOCATION() << "create subscriber failed." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    h_sub->handle_ = new HmwSubscriberImpl(g_sub, g_listener);
    return h_sub;
}

hmw_ret_t hmw_domain_participant_delete_subscriber(hmw_domain_participant_t* participant,
                                                   hmw_subscriber_t* sub)
{
    auto g_participant =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)->GsddsDomainParticipant();
    auto sub_impl = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_);
    auto g_sub = sub_impl->GsddsSubscriber();
    auto g_ret = g_participant->delete_subscriber(g_sub);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete subscriber failed." << LOG_ENDL;
        return h_ret;
    }

    delete sub_impl;
    hmw_subscriber_free(sub);
    return HMW_RETCODE_OK;
}

// DATAREADER
hmw_datareader_listener_t*
hmw_create_datareader_listener(hmw_datareader_listener_callbacks_t callbacks)
{
    hmw_datareader_listener_t* listener = hmw_datareader_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = (new DataReaderListenerImpl(callbacks));
    if (!listener->handle_)
        LOG_ERROR() << "DataReaderListenerImpl memory allocation failed." << LOG_ENDL;
    return listener;
}

hmw_ret_t hmw_delete_datareader_listener(hmw_datareader_listener_t* listener)
{
    DataReaderListenerImpl* listener_impl =
        reinterpret_cast<DataReaderListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete datareader listener because it's entity still exist."
                    << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    hmw_datareader_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_datareader_t* hmw_subscriber_create_datareader(hmw_subscriber_t* sub,
                                                   hmw_topic_description_t* topic_desc,
                                                   hmw_datareader_qos_t* qos,
                                                   hmw_datareader_listener_t* listener,
                                                   hmw_status_mask_t mask)
{
    hmw_ret_t h_ret = HMW_RETCODE_OK;
    hmw_datareader_t* h_reader = hmw_datareader_allocate();
    if (!h_reader) {
        LOG_ERROR_WITH_LOCATION() << "hmw datareader allocate failed." << LOG_ENDL;
        return nullptr;
    }

    GsReaderQosPtr g_qos = std::make_shared<DataReaderQos>();
    if (gs_conf.reader_qos) {
        g_qos = gs_conf.reader_qos;
    }

    h_ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToGsdds(qos, g_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader qos failed." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    DDS::StatusMask g_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToGsdds(mask, &g_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader statusmask failed." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    DataReaderListenerImpl* g_listener =
        listener ? reinterpret_cast<DataReaderListenerImpl*>(listener->handle_) : nullptr;

    auto g_topic = reinterpret_cast<HmwTopicImpl*>(topic_desc->handle_)->GsddsTopic();
    auto g_sub = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_)->GsddsSubscriber();
    auto g_reader = g_sub->create_datareader(g_topic, *g_qos, g_listener, g_mask);
    if (!g_reader) {
        LOG_ERROR_WITH_LOCATION() << "create datareader failed." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    h_reader->handle_ = new HmwDataReaderImpl(g_reader, g_listener);
    return h_reader;
}

hmw_ret_t hmw_subscriber_delete_datareader(hmw_subscriber_t* sub, hmw_datareader_t* reader)
{
    auto reader_impl = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_);
    auto g_reader = reader_impl->GsddsDataReader();
    auto g_sub = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_)->GsddsSubscriber();

    auto g_ret = g_sub->delete_datareader(g_reader);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete datareader failed." << LOG_ENDL;
        return h_ret;
    }

    delete reader_impl;
    hmw_datareader_free(reader);
    return HMW_RETCODE_OK;
}

hmw_ret_t
hmw_datareader_read_next_sample(hmw_datareader_t* reader, hmw_data data, hmw_sample_info_t* sample_info)
{
    DDS::SampleInfo _info;
    auto g_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->GsddsDataReader();
    void* g_data;
    DataConverter::GetInstance()->ConvertDataFromGsddsToHmw(&g_data, data);
    auto g_ret = g_reader->read_next_sample(g_data, _info);
    if (DDS::RETCODE_OK == g_ret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(sample_info,
                                                                                   &_info);
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
}

hmw_ret_t
hmw_datareader_take_next_sample(hmw_datareader_t* reader, hmw_data data, hmw_sample_info_t* sample_info)
{
    DDS::SampleInfo _info;
    auto g_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->GsddsDataReader();
    void* g_data;
    DataConverter::GetInstance()->ConvertDataFromGsddsToHmw(&g_data, data);
    auto g_ret = g_reader->take_next_sample(g_data, _info);
    if (DDS::RETCODE_OK == g_ret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToHmw(sample_info,
                                                                                   &_info);
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);
}

hmw_guid_t hmw_datareader_get_guid(hmw_datareader_t* reader)
{
    auto g_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->GsddsDataReader();
    auto g_guid = gstone::core::GUID();  // mock
    return GuidConverter::GetInstance()->ConvertGuidFromGsddsToHmw(g_guid);
}
