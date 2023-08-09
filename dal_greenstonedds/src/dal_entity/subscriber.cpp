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
#include "dal/subscriber.h"
#include "dal_greenstonedds/converter/StatusConverter.hpp"
#include "dal_greenstonedds/converter/StatusMaskConverter.hpp"
#include "dal_greenstonedds/converter/RetTypeConverter.hpp"
#include "dal_greenstonedds/converter/QosConverter.hpp"
#include "dal_greenstonedds/converter/RetTypeConverter.hpp"
#include "dal_greenstonedds/converter/DataConverter.hpp"
#include "dal_greenstonedds/converter/SampleInfoConverter.hpp"
#include "dal_greenstonedds/converter/GuidConverter.hpp"
#include "dal_greenstonedds/entity_impl/DalDomainParticipantImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalSubscriberImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalDataReaderImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalTopicImpl.hpp"
#include "dal_greenstonedds/listener_impl/SubscriberListenerImpl.hpp"
#include "dal_greenstonedds/listener_impl/DataReaderListenerImpl.hpp"
#include "dal_greenstonedds/utils/log.hpp"
#include "dal_greenstonedds/dal/GsddsConfigLoaderInfo.hpp"

using namespace dds::domain;
using namespace dds::sub;
using namespace DDS;

extern GsddsConfigLoaderInfo gs_conf;

// SUBSCRIBER
dal_subscriber_listener_t*
dal_create_subscriber_listener(dal_subscriber_listener_callbacks_t callbacks)
{
    dal_subscriber_listener_t* listener = dal_subscriber_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new SubscriberListenerImpl(callbacks);
    if (!listener->handle_)
        LOG_ERROR() << "SubscriberListenerImpl memory allocation failed." << LOG_ENDL;
    return listener;
}

dal_ret_t dal_delete_subscriber_listener(dal_subscriber_listener_t* listener)
{
    SubscriberListenerImpl* listener_impl =
        reinterpret_cast<SubscriberListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete subscriber listener because it's entity still exist."
                    << LOG_ENDL;
        return DAL_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    dal_subscriber_listener_free(listener);
    return DAL_RETCODE_OK;
}

dal_subscriber_t* dal_domain_participant_create_subscriber(dal_domain_participant_t* participant,
                                                           dal_subscriber_qos_t* qos,
                                                           dal_subscriber_listener_t* listener,
                                                           dal_status_mask_t mask)
{
    dal_ret_t d_ret = DAL_RETCODE_OK;
    dal_subscriber_t* d_sub = dal_subscriber_allocate();
    if (!d_sub) {
        LOG_ERROR_WITH_LOCATION() << "dal subscriber allocate failed." << LOG_ENDL;
        return nullptr;
    }

    GsSubscriberQosPtr g_qos = std::make_shared<SubscriberQos>();
    if (gs_conf.subscriber_qos) {
        g_qos = gs_conf.subscriber_qos;
    }

    d_ret = QosConverter::GetInstance()->ConvertSubscriberQosFromDalToGsdds(qos, g_qos);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber qos failed." << LOG_ENDL;
        dal_subscriber_free(d_sub);
        return nullptr;
    }

    DDS::StatusMask g_mask;
    d_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToGsdds(mask, &g_mask);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber statusmask failed." << LOG_ENDL;
        dal_subscriber_free(d_sub);
        return nullptr;
    }

    SubscriberListenerImpl* g_listener =
        listener ? reinterpret_cast<SubscriberListenerImpl*>(listener->handle_) : nullptr;

    auto g_participant = (reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_))
                             ->GsddsDomainParticipant();
    auto g_sub = g_participant->create_subscriber(*g_qos, g_listener, g_mask);
    if (!g_sub) {
        LOG_ERROR_WITH_LOCATION() << "create subscriber failed." << LOG_ENDL;
        dal_subscriber_free(d_sub);
        return nullptr;
    }

    d_sub->handle_ = new DalSubscriberImpl(g_sub, g_listener);
    return d_sub;
}

dal_ret_t dal_domain_participant_delete_subscriber(dal_domain_participant_t* participant,
                                                   dal_subscriber_t* sub)
{
    auto g_participant =
        reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_)->GsddsDomainParticipant();
    auto sub_impl = reinterpret_cast<DalSubscriberImpl*>(sub->handle_);
    auto g_sub = sub_impl->GsddsSubscriber();
    auto g_ret = g_participant->delete_subscriber(g_sub);
    dal_ret_t d_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToDal(g_ret);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete subscriber failed." << LOG_ENDL;
        return d_ret;
    }

    delete sub_impl;
    dal_subscriber_free(sub);
    return DAL_RETCODE_OK;
}

// DATAREADER
dal_datareader_listener_t*
dal_create_datareader_listener(dal_datareader_listener_callbacks_t callbacks)
{
    dal_datareader_listener_t* listener = dal_datareader_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = (new DataReaderListenerImpl(callbacks));
    if (!listener->handle_)
        LOG_ERROR() << "DataReaderListenerImpl memory allocation failed." << LOG_ENDL;
    return listener;
}

dal_ret_t dal_delete_datareader_listener(dal_datareader_listener_t* listener)
{
    DataReaderListenerImpl* listener_impl =
        reinterpret_cast<DataReaderListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete datareader listener because it's entity still exist."
                    << LOG_ENDL;
        return DAL_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    dal_datareader_listener_free(listener);
    return DAL_RETCODE_OK;
}

dal_datareader_t* dal_subscriber_create_datareader(dal_subscriber_t* sub,
                                                   dal_topic_description_t* topic_desc,
                                                   dal_datareader_qos_t* qos,
                                                   dal_datareader_listener_t* listener,
                                                   dal_status_mask_t mask)
{
    dal_ret_t d_ret = DAL_RETCODE_OK;
    dal_datareader_t* d_reader = dal_datareader_allocate();
    if (!d_reader) {
        LOG_ERROR_WITH_LOCATION() << "dal datareader allocate failed." << LOG_ENDL;
        return nullptr;
    }

    GsReaderQosPtr g_qos = std::make_shared<DataReaderQos>();
    if (gs_conf.reader_qos) {
        g_qos = gs_conf.reader_qos;
    }

    d_ret = QosConverter::GetInstance()->ConvertDataReaderQosFromDalToGsdds(qos, g_qos);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader qos failed." << LOG_ENDL;
        dal_datareader_free(d_reader);
        return nullptr;
    }

    DDS::StatusMask g_mask;
    d_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToGsdds(mask, &g_mask);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader statusmask failed." << LOG_ENDL;
        dal_datareader_free(d_reader);
        return nullptr;
    }

    DataReaderListenerImpl* g_listener =
        listener ? reinterpret_cast<DataReaderListenerImpl*>(listener->handle_) : nullptr;

    auto g_topic = reinterpret_cast<DalTopicImpl*>(topic_desc->handle_)->GsddsTopic();
    auto g_sub = reinterpret_cast<DalSubscriberImpl*>(sub->handle_)->GsddsSubscriber();
    auto g_reader = g_sub->create_datareader(g_topic, *g_qos, g_listener, g_mask);
    if (!g_reader) {
        LOG_ERROR_WITH_LOCATION() << "create datareader failed." << LOG_ENDL;
        dal_datareader_free(d_reader);
        return nullptr;
    }

    d_reader->handle_ = new DalDataReaderImpl(g_reader, g_listener);
    return d_reader;
}

dal_ret_t dal_subscriber_delete_datareader(dal_subscriber_t* sub, dal_datareader_t* reader)
{
    auto reader_impl = reinterpret_cast<DalDataReaderImpl*>(reader->handle_);
    auto g_reader = reader_impl->GsddsDataReader();
    auto g_sub = reinterpret_cast<DalSubscriberImpl*>(sub->handle_)->GsddsSubscriber();

    auto g_ret = g_sub->delete_datareader(g_reader);
    dal_ret_t d_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToDal(g_ret);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete datareader failed." << LOG_ENDL;
        return d_ret;
    }

    delete reader_impl;
    dal_datareader_free(reader);
    return DAL_RETCODE_OK;
}

dal_ret_t
dal_datareader_read_next_sample(dal_datareader_t* reader, dal_data data, dal_sample_info_t* sample_info)
{
    DDS::SampleInfo _info;
    auto g_reader = reinterpret_cast<DalDataReaderImpl*>(reader->handle_)->GsddsDataReader();
    void* g_data;
    DataConverter::GetInstance()->ConvertDataFromGsddsToDal(&g_data, data);
    auto g_ret = g_reader->read_next_sample(g_data, _info);
    if (DDS::RETCODE_OK == g_ret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToDal(sample_info,
                                                                                   &_info);
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromGsddsToDal(g_ret);
}

dal_ret_t
dal_datareader_take_next_sample(dal_datareader_t* reader, dal_data data, dal_sample_info_t* sample_info)
{
    DDS::SampleInfo _info;
    auto g_reader = reinterpret_cast<DalDataReaderImpl*>(reader->handle_)->GsddsDataReader();
    void* g_data;
    DataConverter::GetInstance()->ConvertDataFromGsddsToDal(&g_data, data);
    auto g_ret = g_reader->take_next_sample(g_data, _info);
    if (DDS::RETCODE_OK == g_ret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromGsddsToDal(sample_info,
                                                                                   &_info);
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromGsddsToDal(g_ret);
}

dal_guid_t dal_datareader_get_guid(dal_datareader_t* reader)
{
    auto g_reader = reinterpret_cast<DalDataReaderImpl*>(reader->handle_)->GsddsDataReader();
    auto g_guid = gstone::core::GUID();  // mock
    return GuidConverter::GetInstance()->ConvertGuidFromGsddsToDal(g_guid);
}
