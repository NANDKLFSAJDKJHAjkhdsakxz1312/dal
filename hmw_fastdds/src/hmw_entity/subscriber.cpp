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
#include "hmw_fastdds/converter/StatusConverter.hpp"
#include "hmw_fastdds/converter/StatusMaskConverter.hpp"
#include "hmw_fastdds/converter/RetTypeConverter.hpp"
#include "hmw_fastdds/converter/QosConverter.hpp"
#include "hmw_fastdds/converter/RetTypeConverter.hpp"
#include "hmw_fastdds/converter/DataConverter.hpp"
#include "hmw_fastdds/converter/SampleInfoConverter.hpp"
#include "hmw_fastdds/converter/GuidConverter.hpp"
#include "hmw_fastdds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_fastdds/listener_impl/SubscriberListenerImpl.hpp"
#include "hmw_fastdds/listener_impl/DataReaderListenerImpl.hpp"
#include "hmw_fastdds/utils/log.hpp"
#include "hmw_fastdds/utils/EntityMappingManager.hpp"
#include "hmw_fastdds/config_manager/ConfigManager.hpp"

#include "rmw_fastrtps_shared_cpp/TypeSupport.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"

#include "fastdds/dds/core/StackAllocatedSequence.hpp"

using namespace eprosima::fastdds::dds;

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

    auto f_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                             ->FastddsDomainParticipant();

    SubscriberQos f_qos;
    if (!ConfigManager::GetInstance()->getFastddsProfilePath().empty()) {
        try {
            f_participant->get_subscriber_qos_from_profile("subscriber_profile", f_qos);
        }
        catch (...) {
            LOG_ERROR_WITH_LOCATION() << "subscriber qos in xml are not effective.";
        }
    } else {
        ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToFastdds(qos, &f_qos);
        if (HMW_RETCODE_OK != ret) {
            LOG_ERROR_WITH_LOCATION() << "convert subscriber qos failed." << LOG_ENDL;
            hmw_subscriber_free(h_sub);
            return nullptr;
        }
    }

    StatusMask f_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber statusmask failed." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    SubscriberListenerImpl* f_listener =
        listener ? reinterpret_cast<SubscriberListenerImpl*>(listener->handle_) : nullptr;

    auto f_sub = f_participant->create_subscriber(f_qos, f_listener, f_mask);
    if (!f_sub) {
        LOG_ERROR_WITH_LOCATION() << "create subscriber failed." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    h_sub->handle_ = new HmwSubscriberImpl(f_sub, f_listener);
    return h_sub;
}

hmw_ret_t hmw_domain_participant_delete_subscriber(hmw_domain_participant_t* participant,
                                                   hmw_subscriber_t* sub)
{
    auto f_participant = reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
                             ->FastddsDomainParticipant();
    auto sub_impl = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_);
    auto f_sub = sub_impl->FastddsSubscriber();
    ReturnCode_t f_ret = f_participant->delete_subscriber(f_sub);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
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

    if (!topic_desc || !topic_desc->handle_) {
        LOG_ERROR_WITH_LOCATION() << "topic description is nullptr." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    if (!topic_desc->type_support_impl_) {
        LOG_ERROR_WITH_LOCATION() << "topic description type support is nullptr." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }
    h_reader->type_support_impl_ = topic_desc->type_support_impl_;

    auto f_sub = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_)->FastddsSubscriber();

    DataReaderQos f_qos;
    if (!ConfigManager::GetInstance()->getFastddsProfilePath().empty()) {
        try {
            f_sub->get_datareader_qos_from_profile("datareader_profile", f_qos);
        }
        catch (...) {
            LOG_ERROR_WITH_LOCATION() << "datareader qos in xml are not effective.";
        }
    } else {
        h_ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToFastdds(qos, &f_qos);
        if (HMW_RETCODE_OK != h_ret) {
            LOG_ERROR_WITH_LOCATION() << "convert datareader qos failed." << LOG_ENDL;
            hmw_datareader_free(h_reader);
            return nullptr;
        }
    }

    StatusMask f_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader statusmask failed." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    DataReaderListenerImpl* f_listener =
        listener ? reinterpret_cast<DataReaderListenerImpl*>(listener->handle_) : nullptr;

    auto f_topic = reinterpret_cast<HmwTopicImpl*>(topic_desc->handle_)->FastddsTopic();
    auto f_reader = f_sub->create_datareader(f_topic, f_qos, f_listener, f_mask);
    if (!f_reader) {
        LOG_ERROR_WITH_LOCATION() << "create datareader failed." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    EntityMappingManager::GetInstance()->AddDataReader(f_reader, h_reader);
    h_reader->handle_ = new HmwDataReaderImpl(f_reader, f_listener);
    return h_reader;
}

hmw_ret_t hmw_subscriber_delete_datareader(hmw_subscriber_t* sub, hmw_datareader_t* reader)
{
    auto reader_impl = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_);
    auto f_reader = reader_impl->FastddsDataReader();
    auto f_sub = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_)->FastddsSubscriber();

    ReturnCode_t f_ret = f_sub->delete_datareader(f_reader);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete datareader failed." << LOG_ENDL;
        return h_ret;
    }

    EntityMappingManager::GetInstance()->RemoveDataReader(f_reader);

    delete reader_impl;
    hmw_datareader_free(reader);
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_datareader_read_next_sample(hmw_datareader_t* reader,
                                          hmw_data data,
                                          hmw_sample_info_t* h_sample_info)
{
    auto f_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->FastddsDataReader();

    rmw_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = data;
    sdata.impl = reader->type_support_impl_;

    StackAllocatedSequence<void*, 1> data_values;
    const_cast<void**>(data_values.buffer())[0] = &sdata;
    SampleInfoSeq info_seq{1};
    ReturnCode_t f_ret = f_reader->read(data_values, info_seq, 1);
    if (ReturnCode_t::RETCODE_OK == f_ret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromFastddsToHmw(
            h_sample_info, &(info_seq[0]));
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
}

hmw_ret_t hmw_datareader_take_next_sample(hmw_datareader_t* reader,
                                          hmw_data data,
                                          hmw_sample_info_t* h_sample_info)
{
    auto f_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->FastddsDataReader();

    rmw_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = data;
    sdata.impl = reader->type_support_impl_;

    StackAllocatedSequence<void*, 1> data_values;
    const_cast<void**>(data_values.buffer())[0] = &sdata;
    SampleInfoSeq info_seq{1};
    ReturnCode_t f_ret = f_reader->take(data_values, info_seq, 1);
    if (ReturnCode_t::RETCODE_OK == f_ret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromFastddsToHmw(
            h_sample_info, &(info_seq[0]));
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
}

hmw_guid_t hmw_datareader_get_guid(hmw_datareader_t* reader)
{
    hmw_guid_t h_guid = {0};
    auto f_reader = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->FastddsDataReader();
    auto f_guid = f_reader->guid();
    GuidConverter::GetInstance()->ConvertGuidFromFastddsToHmw(&f_guid, &h_guid);
    return h_guid;
}
