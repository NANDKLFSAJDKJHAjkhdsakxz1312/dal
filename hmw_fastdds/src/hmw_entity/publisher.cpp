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
#include "hmw/config_loader.h"
#include "hmw_fastdds/converter/StatusConverter.hpp"
#include "hmw_fastdds/converter/StatusMaskConverter.hpp"
#include "hmw_fastdds/converter/QosConverter.hpp"
#include "hmw_fastdds/converter/RetTypeConverter.hpp"
#include "hmw_fastdds/converter/DataConverter.hpp"
#include "hmw_fastdds/converter/InstanceHandleConverter.hpp"
#include "hmw_fastdds/converter/GuidConverter.hpp"
#include "hmw_fastdds/converter/WriteParamsConverter.hpp"
#include "hmw_fastdds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwPublisherImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_fastdds/listener_impl/PublisherListenerImpl.hpp"
#include "hmw_fastdds/listener_impl/DataWriterListenerImpl.hpp"
#include "hmw_fastdds/utils/log.hpp"
#include "hmw_fastdds/config_manager/ConfigManager.hpp"

#include "rmw_fastrtps_shared_cpp/TypeSupport.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"

using namespace eprosima::fastdds::dds;
using namespace eprosima::fastrtps::rtps;

extern const hmw_instance_handle_t HMW_HANDLE_NIL;

// PUBLISHER
hmw_publisher_listener_t*
hmw_create_publisher_listener(hmw_publisher_listener_callbacks_t callbacks)
{
    hmw_publisher_listener_t* listener = hmw_publisher_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new PublisherListenerImpl(callbacks);
    if (!listener->handle_) {
        LOG_ERROR() << "PublisherListenerImpl memory allocation failed." << LOG_ENDL;
        hmw_publisher_listener_free(listener);
        return nullptr;
    }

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
    auto f_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                             ->FastddsDomainParticipant();

    PublisherQos f_qos;
    if (!ConfigManager::GetInstance()->getFastddsProfilePath().empty()) {
        try {
            f_participant->get_publisher_qos_from_profile("publisher_profile", f_qos);
        }
        catch (...) {
            LOG_ERROR_WITH_LOCATION() << "publisher qos in xml are not effective.";
        }
    } else {
        h_ret = QosConverter::GetInstance()->ConvertPublisherQosFromHmwToFastdds(qos, &f_qos);
        if (HMW_RETCODE_OK != h_ret) {
            LOG_ERROR_WITH_LOCATION() << "convert publisher qos failed." << LOG_ENDL;
            hmw_publisher_free(h_pub);
            return nullptr;
        }
    }

    StatusMask f_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert publisher statusmask failed." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    PublisherListenerImpl* f_listener =
        listener ? reinterpret_cast<PublisherListenerImpl*>(listener->handle_) : nullptr;

    auto f_pub = f_participant->create_publisher(f_qos, f_listener, f_mask);
    if (!f_pub) {
        LOG_ERROR_WITH_LOCATION() << "create publisher failed." << LOG_ENDL;
        hmw_publisher_free(h_pub);
        return nullptr;
    }

    h_pub->handle_ = new HmwPublisherImpl(f_pub, f_listener);
    return h_pub;
}

hmw_ret_t hmw_domain_participant_delete_publisher(hmw_domain_participant_t* participant,
                                                  hmw_publisher_t* pub)
{
    auto f_participant = reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
                             ->FastddsDomainParticipant();
    auto pub_impl = reinterpret_cast<HmwPublisherImpl*>(pub->handle_);
    auto f_pub = pub_impl->FastddsPublisher();
    ReturnCode_t f_ret = f_participant->delete_publisher(f_pub);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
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
    if (!listener->handle_) {
        LOG_ERROR() << "DataWriterListenerImpl memory allocation failed." << LOG_ENDL;
        hmw_datawriter_listener_free(listener);
        return nullptr;
    }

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

    if (!topic || !topic->handle_) {
        LOG_ERROR_WITH_LOCATION() << "topic is nullptr." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    if (!topic->type_support_impl_) {
        LOG_ERROR_WITH_LOCATION() << "topic type support is nullptr." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }
    h_writer->type_support_impl_ = topic->type_support_impl_;

    auto f_pub = reinterpret_cast<HmwPublisherImpl*>(pub->handle_)->FastddsPublisher();

    DataWriterQos f_qos;
    if (!ConfigManager::GetInstance()->getFastddsProfilePath().empty()) {
        try {
            f_pub->get_datawriter_qos_from_profile("datawriter_profile", f_qos);
        }
        catch (...) {
            LOG_ERROR_WITH_LOCATION()
                << "load xml failed, datawriter qos in xml are not effective.";
        }
    } else {
        h_ret = QosConverter::GetInstance()->ConvertDataWriterQosFromHmwToFastdds(qos, &f_qos);
        if (HMW_RETCODE_OK != h_ret) {
            LOG_ERROR_WITH_LOCATION() << "convert datawriter qos failed." << LOG_ENDL;
            hmw_datawriter_free(h_writer);
            return nullptr;
        }
    }

    StatusMask f_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datawriter statusmask failed." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    DataWriterListenerImpl* f_listener =
        listener ? reinterpret_cast<DataWriterListenerImpl*>(listener->handle_) : nullptr;

    auto f_topic = reinterpret_cast<HmwTopicImpl*>(topic->handle_)->FastddsTopic();
    auto f_writer = f_pub->create_datawriter(f_topic, f_qos, f_listener, f_mask);
    if (!f_writer) {
        LOG_ERROR_WITH_LOCATION() << "create datawriter failed." << LOG_ENDL;
        hmw_datawriter_free(h_writer);
        return nullptr;
    }

    h_writer->handle_ = new HmwDataWriterImpl(f_writer, f_listener);
    return h_writer;
}

hmw_ret_t hmw_publisher_delete_datawriter(hmw_publisher_t* pub, hmw_datawriter_t* writer)
{
    auto writer_impl = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_);
    auto f_writer = writer_impl->FastddsDataWriter();
    auto f_pub = reinterpret_cast<HmwPublisherImpl*>(pub->handle_)->FastddsPublisher();

    ReturnCode_t f_ret = f_pub->delete_datawriter(f_writer);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return h_ret;
    }

    delete writer_impl;
    hmw_datawriter_free(writer);
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_datawriter_write(hmw_datawriter_t* writer,
                               hmw_data data,
                               hmw_instance_handle_t handle = HMW_HANDLE_NIL)
{
    InstanceHandle_t f_handle;
    ReturnCode_t f_ret = HMW_RETCODE_OK;
    hmw_ret_t h_ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromHmwToFastdds(
        &handle, &f_handle);
    if (HMW_RETCODE_OK != h_ret)
        return h_ret;

    auto f_writer = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)->FastddsDataWriter();

    rmw_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = static_cast<void*>(data);
    sdata.impl = writer->type_support_impl_;

    f_ret = f_writer->write(&sdata, f_handle);
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
}

hmw_ret_t hmw_datawriter_write_with_params(hmw_datawriter_t* writer,
                                           hmw_data data,
                                           hmw_write_params_t* write_params)
{
    WriteParams f_params;
    ReturnCode_t f_ret = HMW_RETCODE_OK;
    auto f_writer = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)->FastddsDataWriter();

    WriteParamsConverter::GetInstance()->ConvertWriteParamsFromHmwToFastdds(write_params,
                                                                            &f_params);
    rmw_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = static_cast<void*>(data);
    sdata.impl = writer->type_support_impl_;

    if (!f_writer->write(&sdata, f_params)) {
        f_ret = HMW_RETCODE_ERROR;
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
}

hmw_guid_t hmw_datawriter_get_guid(hmw_datawriter_t* writer)
{
    hmw_guid_t h_guid = {0};
    auto f_writer = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_)->FastddsDataWriter();
    auto f_guid = f_writer->guid();
    GuidConverter::GetInstance()->ConvertGuidFromFastddsToHmw(&f_guid, &h_guid);
    return h_guid;
}
