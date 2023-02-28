/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include "hmw/allocator.h"
#include "hmw/subscriber.h"
#include "hmw_fastdds/converter/StatusConverter.hpp"
#include "hmw_fastdds/converter/StatusMaskConverter.hpp"
#include "hmw_fastdds/converter/RetTypeConverter.hpp"
#include "hmw_fastdds/converter/QosConverter.hpp"
#include "hmw_fastdds/converter/RetTypeConverter.hpp"
#include "hmw_fastdds/converter/DataConverter.hpp"
#include "hmw_fastdds/converter/SampleInfoConverter.hpp"
#include "hmw_fastdds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_fastdds/listener_impl/SubscriberListenerImpl.hpp"
#include "hmw_fastdds/listener_impl/DataReaderListenerImpl.hpp"
#include "hmw_fastdds/utils/log.hpp"

using namespace eprosima::fastdds::dds;

// SUBSCRIBER
hmw_subscriber_listener_t *
hmw_create_subscriber_listener(hmw_subscriber_listener_callbacks_t * callbacks)
{
    hmw_subscriber_listener_t * listener = hmw_subscriber_listener_allocate();
    listener->handle_ = new SubscriberListenerImpl(*callbacks);
    if (!listener->handle_)
        LOG_ERROR() << "SubscriberListenerImpl memory allocation failed." << LOG_ENDL;
    return listener;
}

hmw_ret_t
hmw_delete_subscriber_listener(hmw_subscriber_listener_t * listener)
{
    SubscriberListenerImpl* listener_impl =
        reinterpret_cast<SubscriberListenerImpl *>(listener->handle_);
    if (listener_impl->ref_count.Get() > 0) {
        LOG_ERROR() <<
            "can't delete subscriber listener because it's entity "
            "still exist." << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    hmw_subscriber_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_subscriber_t *
hmw_domain_participant_create_subscriber(
    hmw_domain_participant_t * participant,
    hmw_subscriber_qos_t * qos,
    hmw_subscriber_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_subscriber_t * subscriber = hmw_subscriber_allocate();

    SubscriberQos f_qos;
    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToFastdds(
        qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    SubscriberListenerImpl * f_listener =
        listener ?
        reinterpret_cast<SubscriberListenerImpl *>(listener->handle_) :
        nullptr;
    
    auto f_participant = (reinterpret_cast<HmwDomainParticipantImpl *>(participant->handle_))->
        fastddsDomainParticipant();
    auto f_sub = f_participant->create_subscriber(f_qos, f_listener, f_mask);
    if (f_sub) {
        subscriber->handle_ = new HmwSubscriberImpl(f_sub, f_listener);
        if (!subscriber->handle_)
            LOG_ERROR() << "HmwSubscriberImpl memory allocation failed." << LOG_ENDL;
    }

    return subscriber;
}

hmw_ret_t
hmw_domain_participant_delete_subscriber(
    hmw_domain_participant_t * participant,
    hmw_subscriber_t * sub)
{
    auto f_participant = reinterpret_cast<HmwDomainParticipantImpl *>(participant->handle_)->
        fastddsDomainParticipant();
    auto sub_impl = reinterpret_cast<HmwSubscriberImpl *>(sub->handle_);
    auto f_sub = sub_impl->fastddsSubscriber();
    ReturnCode_t fret = f_participant->delete_subscriber(f_sub);
    hmw_ret_t hret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);
    if (HMW_RETCODE_OK != hret) {
        LOG_ERROR_WITH_LOCATION() << "delete subscriber failed." << LOG_ENDL;
        return hret;
    }
        
    delete sub_impl;
    hmw_subscriber_free(sub);
    return HMW_RETCODE_OK;
}

// DATAREADER
hmw_datareader_listener_t *
hmw_create_datareader_listener(hmw_datareader_listener_callbacks_t * callbacks)
{
    hmw_datareader_listener_t * listener = hmw_datareader_listener_allocate();
    listener->handle_ = (new DataReaderListenerImpl(*callbacks));
    if (!listener->handle_)
        LOG_ERROR() << "DataReaderListenerImpl memory allocation failed." << LOG_ENDL;
    return listener;
}

hmw_ret_t
hmw_delete_datareader_listener(hmw_datareader_listener_t * listener)
{

    DataReaderListenerImpl* listener_impl =
        reinterpret_cast<DataReaderListenerImpl *>(listener->handle_);
    if (listener_impl->ref_count.Get() > 0) {
        LOG_ERROR() <<
            "can't delete datareader listener because it's entity "
            "still exist." << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    hmw_datareader_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_datareader_t *
hmw_subscriber_create_datareader(
    hmw_subscriber_t * sub,
    hmw_topic_description_t * topic_desc,
    hmw_datareader_qos_t * qos,
    hmw_datareader_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_datareader_t * datareader = hmw_datareader_allocate();

    DataReaderQos f_qos;
    ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToFastdds(
        qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    DataReaderListenerImpl * f_listener =
        listener ?
        reinterpret_cast<DataReaderListenerImpl *>(listener->handle_) :
        nullptr;

    auto f_topic = reinterpret_cast<HmwTopicImpl *>(topic_desc->handle_)->fastddsTopic();
    auto f_sub = reinterpret_cast<HmwSubscriberImpl *>(sub->handle_)->fastddsSubscriber();
    auto f_reader = f_sub->create_datareader(f_topic, f_qos, f_listener, f_mask);
    if (f_reader) {
        datareader->handle_ = new HmwDataReaderImpl(f_reader, f_listener);
        if (!datareader->handle_)
            LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
    }
    return datareader;
}

hmw_ret_t
hmw_subscriber_delete_datareader(
    hmw_subscriber_t * sub,
    hmw_datareader_t * reader)
{
    auto reader_impl = reinterpret_cast<HmwDataReaderImpl *>(reader->handle_);
    auto f_reader = reader_impl->fastddsDataReader();
    auto f_sub = reinterpret_cast<HmwSubscriberImpl *>(sub->handle_)->fastddsSubscriber();

    ReturnCode_t fret = f_sub->delete_datareader(f_reader);
    hmw_ret_t hret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);
    if (HMW_RETCODE_OK != hret) {
        LOG_ERROR_WITH_LOCATION() << "delete datareader failed." << LOG_ENDL;
        return hret;
    }
        

    delete reader_impl;
    hmw_datareader_free(reader);
    return HMW_RETCODE_OK; 
}

hmw_ret_t
hmw_datareader_read_next_sample(
    hmw_datareader_t * reader,
    Data data,
    hmw_sample_info_t* sample_info)
{
    SampleInfo _info;
    auto f_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->fastddsDataReader();
    void * f_data = DataConverter::GetInstance()->ConvertDataFromHmwToFastdds(data);
    ReturnCode_t fret = f_reader->read_next_sample(f_data, &_info);
    if (ReturnCode_t::RETCODE_OK == fret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromFastddsToHmw(sample_info, &_info);
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         
}

hmw_ret_t
hmw_datareader_take_next_sample(
    hmw_datareader_t * reader,
    Data data,
    hmw_sample_info_t* sample_info)
{
    SampleInfo _info;
    auto f_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->fastddsDataReader();
    void * f_data = DataConverter::GetInstance()->ConvertDataFromHmwToFastdds(data);
    ReturnCode_t fret = f_reader->take_next_sample(f_data, &_info);
    if (ReturnCode_t::RETCODE_OK == fret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromFastddsToHmw(sample_info, &_info);
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret); 
}
