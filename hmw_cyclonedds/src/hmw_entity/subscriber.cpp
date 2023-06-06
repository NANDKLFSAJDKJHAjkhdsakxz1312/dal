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
#include "hmw/config_loader.h"
#include "hmw_cyclonedds/converter/StatusConverter.hpp"
#include "hmw_cyclonedds/converter/StatusMaskConverter.hpp"
#include "hmw_cyclonedds/converter/RetTypeConverter.hpp"
#include "hmw_cyclonedds/converter/QosConverter.hpp"
#include "hmw_cyclonedds/converter/RetTypeConverter.hpp"
#include "hmw_cyclonedds/converter/DataConverter.hpp"
#include "hmw_cyclonedds/converter/SampleInfoConverter.hpp"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"
#include "hmw_cyclonedds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_cyclonedds/listener_impl/SubscriberListenerImpl.hpp"
#include "hmw_cyclonedds/listener_impl/DataReaderListenerImpl.hpp"
#include "hmw_cyclonedds/utils/log.hpp"

// SUBSCRIBER
hmw_subscriber_listener_t*
hmw_create_subscriber_listener(hmw_subscriber_listener_callbacks_t callbacks)
{
    hmw_subscriber_listener_t* listener = hmw_subscriber_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new SubscriberListenerImpl(callbacks);
    if (!listener->handle_) {
        LOG_ERROR() << "SubscriberListenerImpl memory allocation failed." << LOG_ENDL;
        hmw_subscriber_listener_free(listener);
        return nullptr;
    }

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
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_subscriber_t* h_sub = hmw_subscriber_allocate();
    if (!h_sub) {
        LOG_ERROR_WITH_LOCATION() << "hmw subscriber allocate failed." << LOG_ENDL;
        return nullptr;
    }

    SubscriberListenerImpl* c_listener_impl =
        listener ? reinterpret_cast<SubscriberListenerImpl*>(listener->handle_) : nullptr;
    dds_listener_t *c_listener = NULL;
    if (c_listener_impl != nullptr) {
        c_listener = c_listener_impl->CycloneDDSListener();
    }

    dds_entity_t c_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                             ->CycloneddsDomainParticipant();
    if (c_participant < 0) {
        LOG_ERROR() << "cyclone participant is invalid." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    dds_qos_t *c_qos = dds_create_qos();
    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToCyclonedds(qos, c_qos);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber qos failed." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        dds_delete_qos(c_qos);
        return nullptr;
    }


    dds_entity_t c_sub = dds_create_subscriber(c_participant, c_qos, c_listener);
    dds_delete_qos(c_qos);
    if (c_sub < 0) {
        LOG_ERROR_WITH_LOCATION() << "create subscriber failed." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    h_sub->handle_ = new HmwSubscriberImpl(c_sub, c_listener_impl);

    uint32_t c_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToCyclonedds(mask, &c_mask);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber statusmask failed." << LOG_ENDL;
        return h_sub;
    }
    if (c_mask == 0u) {
        c_mask = CYCLONE_SUBSCRIBER_STATUS_MASK;
    }
    if (dds_set_status_mask(c_sub, c_mask) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "set subscriber status mask failed." << LOG_ENDL;
        return h_sub;
    }

    return h_sub;
}

hmw_ret_t hmw_domain_participant_delete_subscriber(hmw_domain_participant_t* participant,
                                                   hmw_subscriber_t* sub)
{
    auto sub_impl = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_);
    dds_entity_t c_sub = sub_impl->CycloneddsSubscriber();
    dds_return_t c_ret = dds_delete(c_sub);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromCycloneddsToHmw(c_ret);
    if (h_ret != HMW_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete subscriber failed." << ", c_ret = " << c_ret <<  LOG_ENDL;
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
    if (!listener->handle_) {
        LOG_ERROR() << "DataReaderListenerImpl memory allocation failed." << LOG_ENDL;
        hmw_datareader_listener_free(listener);
        return nullptr;
    }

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

    dds_entity_t c_sub = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_)->CycloneddsSubscriber();
    // dds_entity_t c_participant = dds_get_participant(c_sub);
    if (c_sub < 0) {
        LOG_ERROR() << "cyclone participant is invalid." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    DataReaderListenerImpl* c_listener_impl =
        listener ? reinterpret_cast<DataReaderListenerImpl*>(listener->handle_) : nullptr;
    dds_listener_t *c_listener = NULL;
    if (c_listener_impl != nullptr) {
        c_listener = c_listener_impl->CycloneDDSListener();
    }

    dds_entity_t c_topic = reinterpret_cast<HmwTopicImpl*>(topic_desc->handle_)->CycloneddsTopic();
    if (c_topic < 0) {
        LOG_ERROR() << "cyclone topic is invalid." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    dds_qos_t *c_qos = dds_create_qos();
    h_ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToCyclonedds(qos, c_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader qos failed." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        dds_delete_qos(c_qos);
        return nullptr;
    }

    dds_entity_t c_reader = dds_create_reader(c_sub, c_topic, c_qos, c_listener);
    dds_delete_qos(c_qos);
    if (c_reader < 0) {
        LOG_ERROR_WITH_LOCATION() << "create datareader failed." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    h_reader->handle_ = new HmwDataReaderImpl(c_reader, c_listener_impl);

    uint32_t c_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToCyclonedds(mask, &c_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader statusmask failed." << LOG_ENDL;
        return h_reader;
    }
    if (c_mask == 0u) {
        c_mask = CYCLONE_READER_STATUS_MASK;
    }
    if (dds_set_status_mask(c_reader, c_mask) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "set datareader status mask failed." << LOG_ENDL;
        return h_reader;
    }

    return h_reader;
}

hmw_ret_t hmw_subscriber_delete_datareader(hmw_subscriber_t* sub, hmw_datareader_t* reader)
{
    auto reader_impl = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_);
    dds_entity_t c_reader = reader_impl->CycloneddsDataReader();
    dds_return_t c_ret = dds_delete(c_reader);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromCycloneddsToHmw(c_ret);
    if (h_ret != HMW_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete datareader failed." << ", c_ret = " << c_ret << LOG_ENDL;
        return h_ret;
    }

    delete reader_impl;
    hmw_datareader_free(reader);
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_datareader_read_next_sample(hmw_datareader_t* reader,
                                          hmw_data data,
                                          hmw_sample_info_t* h_sample_info)
{
    dds_entity_t c_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->CycloneddsDataReader();
    dds_sample_info_t c_sample_info;
    void* c_data;
    DataConverter::GetInstance()->ConvertDataFromCycloneddsToHmw(&c_data, data);
    int c_ret = dds_read(c_reader, &c_data, &c_sample_info, 1, 1);
    if (c_ret > 0 && c_sample_info.valid_data) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromCycloneddsToHmw(
            h_sample_info, &c_sample_info);
    }
    if (c_ret == 0) {
        return HMW_RETCODE_NO_DATA;
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromCycloneddsToHmw(c_ret);
}

hmw_ret_t hmw_datareader_take_next_sample(hmw_datareader_t* reader,
                                          hmw_data data,
                                          hmw_sample_info_t* h_sample_info)
{
    dds_entity_t c_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->CycloneddsDataReader();
    const int MAX_SAMPLES = 1;
    dds_sample_info_t c_sample_info;
    void* c_data;
    DataConverter::GetInstance()->ConvertDataFromCycloneddsToHmw(&c_data, data);
    int c_ret = dds_take(c_reader, &c_data, &c_sample_info, 1, 1);
    if (c_ret > 0 && c_sample_info.valid_data) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromCycloneddsToHmw(
            h_sample_info, &c_sample_info);
    }
    if (c_ret == 0) {
        return HMW_RETCODE_NO_DATA;
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromCycloneddsToHmw(c_ret);
}

hmw_guid_t hmw_datareader_get_guid(hmw_datareader_t* reader)
{
    hmw_guid_t h_guid = {0};
    dds_entity_t c_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->CycloneddsDataReader();
    dds_guid_t c_guid;
    if (dds_get_guid(c_reader, &c_guid) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "get gudi by entity failed." << LOG_ENDL;
        return h_guid;
    }
    ddsi_guid_t c_guid_s;
    memcpy(&c_guid_s, &c_guid, sizeof(dds_guid_t));
    GuidConverter::GetInstance()->ConvertGuidFromCycloneddsToHmw(&c_guid_s, &h_guid);
    return h_guid;
}
