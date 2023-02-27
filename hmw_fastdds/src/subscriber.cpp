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
#include "hmw_fastdds/StatusConverter.hpp"
#include "hmw_fastdds/StatusMaskConverter.hpp"
#include "hmw_fastdds/RetTypeConverter.hpp"
#include "hmw_fastdds/QosConverter.hpp"
#include "hmw_fastdds/RetTypeConverter.hpp"
#include "hmw_fastdds/DataConverter.hpp"
#include "hmw_fastdds/SampleInfoConverter.hpp"
#include "hmw_fastdds/HmwDomainParticipantImpl.hpp"
#include "hmw_fastdds/HmwSubscriberImpl.hpp"
#include "hmw_fastdds/HmwDataReaderImpl.hpp"
#include "hmw_fastdds/HmwTopicImpl.hpp"
#include "hmw_fastdds/SubscriberListenerImpl.hpp"
#include "hmw_fastdds/DataReaderListenerImpl.hpp"

using namespace eprosima::fastdds::dds;

// SUBSCRIBER
hmw_subscriber_listener_t *
hmw_create_subscriber_listener(hmw_subscriber_listener_callbacks_t * callbacks)
{
    hmw_subscriber_listener_t * listener = hmw_subscriber_listener_allocate();
    listener->handle_ = (void *)(new SubscriberListenerImpl(*callbacks));
    return listener;
}

hmw_ret_t hmw_delete_subscriber_listener(hmw_subscriber_listener_t * listener)
{
    SubscriberListenerImpl* f_listener_impl =
        (SubscriberListenerImpl *)((hmw_subscriber_listener_t *)listener->handle_);
    if (f_listener_impl->ref_count.Get() > 0){
        std::cerr <<
            "[hmw][ERROR]: can't delete subscriber listener because it's subscriber still exist."
            << std::endl;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete((hmw_subscriber_listener_t *)listener->handle_);
    hmw_subscriber_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_subscriber_t * hmw_domain_participant_create_subscriber(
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
        listener ? (SubscriberListenerImpl *)listener->handle_ : nullptr;
    
    Subscriber * f_sub = ((HmwDomainParticipantImpl *)(participant->handle_))->
        fastddsDomainParticipant()->create_subscriber(f_qos, f_listener, f_mask);
    if (f_sub) {
        subscriber->handle_ = new HmwSubscriberImpl(f_sub, f_listener);
    }

    return subscriber;
}

hmw_ret_t hmw_domain_participant_delete_subscriber(
    hmw_domain_participant_t * participant,
    hmw_subscriber_t * sub)
{
    Subscriber * f_sub = ((HmwSubscriberImpl *)sub->handle_)->fastddsSubscriber();
    ReturnCode_t fret = ((HmwDomainParticipantImpl *)(participant->handle_))->
        fastddsDomainParticipant()->delete_subscriber(f_sub);
    
    hmw_ret_t hret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    delete ((HmwSubscriberImpl *)sub->handle_);
    hmw_subscriber_free(sub);
    return HMW_RETCODE_OK;
}

// DATAREADER
hmw_datareader_listener_t *
hmw_create_datareader_listener(hmw_datareader_listener_callbacks_t * callbacks)
{
    hmw_datareader_listener_t * listener = hmw_datareader_listener_allocate();
    listener->handle_ = (void *)(new DataReaderListenerImpl(*callbacks));
    return listener;
}

hmw_ret_t hmw_delete_datareader_listener(hmw_datareader_listener_t * listener)
{

    DataReaderListenerImpl* f_listener_impl =
        (DataReaderListenerImpl *)((hmw_datareader_listener_t *)listener->handle_);
    if (f_listener_impl->ref_count.Get() > 0){
        std::cerr <<
            "[hmw][ERROR]: can't delete datareader listener because it's entity still exist."
            << std::endl;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete((hmw_datareader_listener_t *)listener->handle_);
    hmw_datareader_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_datareader_t * hmw_subscriber_create_datareader(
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
        listener ? (DataReaderListenerImpl *)listener->handle_ : nullptr;
    DataReader * f_reader = ((HmwSubscriberImpl *)sub->handle_)->fastddsSubscriber()->
        create_datareader(
            ((HmwTopicImpl *)(topic_desc->handle_))->fastddsTopic(),
            f_qos,
            f_listener,
            f_mask);
    
    return datareader;
}

hmw_ret_t hmw_subscriber_delete_datareader(
    hmw_subscriber_t * sub,
    hmw_datareader_t * reader)
{
    DataReader * f_reader = ((HmwDataReaderImpl *)reader->handle_)->fastddsDataReader();
    ReturnCode_t fret = ((HmwSubscriberImpl *)sub->handle_)->fastddsSubscriber()->
        delete_datareader(f_reader);

    hmw_ret_t hret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    delete ((HmwDataReaderImpl *)reader->handle_);
    hmw_datareader_free(reader);
    return HMW_RETCODE_OK; 
}

hmw_ret_t hmw_datareader_read_next_sample(
    hmw_datareader_t * reader,
    Data data_value,
    hmw_sample_info_t* sample_info) {
    DataReader * _reader = ((HmwDataReaderImpl*)reader->handle_)->fastddsDataReader();
    SampleInfo _info;

    void * _data = DataConverter::GetInstance()->ConvertDataFromHmwToFastdds(data_value);
    ReturnCode_t fret = _reader->read_next_sample(_data, &_info);
    if (ReturnCode_t::RETCODE_OK == fret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromFastddsToHmw(sample_info, &_info);
    }

    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         
}
hmw_ret_t hmw_datareader_take_next_sample(
    hmw_datareader_t * reader,
    Data data_value,
    hmw_sample_info_t* sample_info) {
    DataReader * _reader = ((HmwDataReaderImpl*)reader->handle_)->fastddsDataReader();
    SampleInfo _info;

    void * _data = DataConverter::GetInstance()->ConvertDataFromHmwToFastdds(data_value);
    ReturnCode_t fret = _reader->take_next_sample(_data, &_info);
    if(ReturnCode_t::RETCODE_OK == fret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromFastddsToHmw(sample_info, &_info);
    }

    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret); 
}
