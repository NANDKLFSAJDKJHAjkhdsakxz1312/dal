/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include "hmw/allocator.h"
#include "hmw/publisher.h"
#include "hmw_fastdds/StatusConverter.hpp"
#include "hmw_fastdds/StatusMaskConverter.hpp"
#include "hmw_fastdds/QosConverter.hpp"
#include "hmw_fastdds/RetTypeConverter.hpp"
#include "hmw_fastdds/DataConverter.hpp"
#include "hmw_fastdds/instance_handle_convert.h"
#include "hmw_fastdds/HmwDomainParticipantImpl.hpp"
#include "hmw_fastdds/HmwPublisherImpl.hpp"
#include "hmw_fastdds/HmwDataWriterImpl.hpp"
#include "hmw_fastdds/HmwTopicImpl.hpp"
#include "hmw_fastdds/PublisherListenerImpl.hpp"
#include "hmw_fastdds/DataWriterListenerImpl.hpp"

using namespace eprosima::fastdds::dds;

const hmw_instance_handle_t HMW_HANDLE_NIL = {0, 0, 0, 0};

// PUBLISHER
hmw_publisher_listener_t *
hmw_create_publisher_listener(hmw_publisher_listener_callbacks_t * callbacks)
{
    hmw_publisher_listener_t * listener = hmw_publisher_listener_allocate();
    listener->handle_ = (void *)(new PublisherListenerImpl(*callbacks));
    return listener;
}

hmw_ret_t hmw_delete_publisher_listener(hmw_publisher_listener_t * listener)
{   
    PublisherListenerImpl* f_listener_impl =
        (PublisherListenerImpl *)((hmw_publisher_listener_t *)listener->handle_);
    if (f_listener_impl->ref_count.Get() > 0){
        std::cerr <<
            "[hmw][ERROR]: can't delete publisher listener because it's publisher still exist."
            << std::endl;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete((hmw_publisher_listener_t *)listener->handle_);
    hmw_publisher_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_publisher_t * hmw_domain_participant_create_publisher(
    hmw_domain_participant_t * participant,
    hmw_publisher_qos_t * qos,
    hmw_publisher_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_publisher_t * publisher = hmw_publisher_allocate();

    PublisherQos f_qos;
    ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToFastdds(
        qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    PublisherListenerImpl * f_listener =
        listener ? (PublisherListenerImpl *)listener->handle_ : nullptr;

    Publisher * f_pub = ((HmwDomainParticipantImpl *)participant->handle_)->
        fastddsDomainParticipant()->create_publisher(f_qos, f_listener, f_mask);
    if (f_pub) {
        publisher->handle_ = new HmwPublisherImpl(f_pub, f_listener);
    }

    return publisher;
}

hmw_ret_t hmw_domain_participant_delete_publisher(
    hmw_domain_participant_t * participant,
    hmw_publisher_t * pub)
{
    Publisher * f_pub = ((HmwPublisherImpl *)pub->handle_)->fastddsPublisher();
    ReturnCode_t fret = ((HmwDomainParticipantImpl *)participant->handle_)->
        fastddsDomainParticipant()->delete_publisher(f_pub);

    hmw_ret_t hret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    delete ((HmwPublisherImpl *)pub->handle_);
    hmw_publisher_free(pub);
    return HMW_RETCODE_OK;  
}

// DATAWRITER
hmw_datawriter_listener_t *
hmw_create_datawriter_listener(hmw_datawriter_listener_callbacks_t * callbacks)
{
    hmw_datawriter_listener_t * listener = hmw_datawriter_listener_allocate();
    listener->handle_ = (void *)(new DataWriterListenerImpl(*callbacks));
    return listener;
}

hmw_ret_t hmw_delete_datawriter_listener(hmw_datawriter_listener_t * listener)
{
    DataWriterListenerImpl * f_listener_impl =
        (DataWriterListenerImpl *)((hmw_datawriter_listener_t *)listener->handle_);
    if (f_listener_impl->ref_count.Get() > 0) {
        std::cerr <<
            "[hmw][ERROR]: can't delete datawriter listener because it's entity still exist."
            << std::endl;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete((hmw_datawriter_listener_t *)listener->handle_);
    hmw_datawriter_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_datawriter_t * hmw_publisher_create_datawriter(
    hmw_publisher_t * pub,
    hmw_topic_t * topic, 
    hmw_datawriter_qos_t * qos,
    hmw_datawriter_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_datawriter_t * datawriter = hmw_datawriter_allocate();

    DataWriterQos f_qos;
    ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToFastdds(
        qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }
    
    StatusMask f_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    DataWriterListenerImpl* f_listener =
        listener ? (DataWriterListenerImpl *)listener->handle_ : nullptr;

    DataWriter * f_writer = ((HmwPublisherImpl *)pub->handle_)->fastddsPublisher()->
        create_datawriter(
            ((HmwTopicImpl *)topic->handle_)->fastddsTopic(),
            f_qos,
            f_listener,
            f_mask);
    if (f_writer) {
        datawriter->handle_ = new HmwDataWriterImpl(f_writer, f_listener);
    }  
    
    return datawriter;
}

hmw_ret_t hmw_publisher_delete_datawriter(
    hmw_publisher_t * pub,
    hmw_datawriter_t * writer)
{
    DataWriter * f_writer = ((HmwDataWriterImpl *)writer->handle_)->fastddsDataWriter();
    ReturnCode_t fret = ((HmwPublisherImpl *)pub->handle_)->fastddsPublisher()->
        delete_datawriter(f_writer);
    
    hmw_ret_t hret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    delete ((HmwDataWriterImpl *)writer->handle_);
    hmw_datawriter_free(writer);
    return HMW_RETCODE_OK; 
}

hmw_ret_t hmw_datawriter_write(
    hmw_datawriter_t * writer,
    Data instance_data,
    hmw_instance_handle_t handle = HMW_HANDLE_NIL)
{
    InstanceHandle_t f_handle;
    hmw_ret_t hret = hmw_convert_instance_handle_from_hmw_to_fastdds(&handle, &f_handle);
        if (HMW_RETCODE_OK != hret)
        return hret;
    void * _data = DataConverter::GetInstance()->ConvertDataFromHmwToFastdds(instance_data);
    ReturnCode_t fret = ((HmwDataWriterImpl *)writer->handle_)->fastddsDataWriter()->write(_data);
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);
}