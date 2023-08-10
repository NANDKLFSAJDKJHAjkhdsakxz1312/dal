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
#include "dal/publisher.h"
#include "dal/config_loader.h"
#include "dal_fastdds/converter/StatusConverter.hpp"
#include "dal_fastdds/converter/StatusMaskConverter.hpp"
#include "dal_fastdds/converter/QosConverter.hpp"
#include "dal_fastdds/converter/RetTypeConverter.hpp"
#include "dal_fastdds/converter/InstanceHandleConverter.hpp"
#include "dal_fastdds/converter/GuidConverter.hpp"
#include "dal_fastdds/converter/WriteParamsConverter.hpp"
#include "dal_fastdds/entity_impl/DalDomainParticipantImpl.hpp"
#include "dal_fastdds/entity_impl/DalPublisherImpl.hpp"
#include "dal_fastdds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_fastdds/entity_impl/DalTopicImpl.hpp"
#include "dal_fastdds/listener_impl/PublisherListenerImpl.hpp"
#include "dal_fastdds/listener_impl/DataWriterListenerImpl.hpp"
#include "dal_fastdds/utils/log.hpp"
#include "dal_fastdds/config_manager/ConfigManager.hpp"

#include "rmw_fastrtps_shared_cpp/TypeSupport.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"

using namespace eprosima::fastdds::dds;
using namespace eprosima::fastrtps::rtps;

extern const dal_instance_handle_t DAL_HANDLE_NIL;

// PUBLISHER
dal_publisher_listener_t*
dal_create_publisher_listener(dal_publisher_listener_callbacks_t callbacks)
{
    dal_publisher_listener_t* listener = dal_publisher_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new PublisherListenerImpl(callbacks);
    if (!listener->handle_) {
        LOG_ERROR() << "PublisherListenerImpl memory allocation failed." << LOG_ENDL;
        dal_publisher_listener_free(listener);
        return nullptr;
    }

    return listener;
}

dal_ret_t dal_delete_publisher_listener(dal_publisher_listener_t* listener)
{
    PublisherListenerImpl* listener_impl =
        reinterpret_cast<PublisherListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete publisher listener because it's entity still exist."
                    << LOG_ENDL;
        return DAL_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    dal_publisher_listener_free(listener);
    return DAL_RETCODE_OK;
}

dal_publisher_t* dal_domain_participant_create_publisher(dal_domain_participant_t* participant,
                                                         dal_publisher_qos_t* qos,
                                                         dal_publisher_listener_t* listener,
                                                         dal_status_mask_t mask)
{
    dal_ret_t d_ret = DAL_RETCODE_OK;
    dal_publisher_t* d_pub = dal_publisher_allocate();
    if (!d_pub) {
        LOG_ERROR_WITH_LOCATION() << "dal publisher allocate failed." << LOG_ENDL;
        return nullptr;
    }
    auto f_participant = (reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_))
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
        d_ret = QosConverter::GetInstance()->ConvertPublisherQosFromDalToFastdds(qos, &f_qos);
        if (DAL_RETCODE_OK != d_ret) {
            LOG_ERROR_WITH_LOCATION() << "convert publisher qos failed." << LOG_ENDL;
            dal_publisher_free(d_pub);
            return nullptr;
        }
    }

    StatusMask f_mask;
    d_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToFastdds(mask, &f_mask);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert publisher statusmask failed." << LOG_ENDL;
        dal_publisher_free(d_pub);
        return nullptr;
    }

    PublisherListenerImpl* f_listener =
        listener ? reinterpret_cast<PublisherListenerImpl*>(listener->handle_) : nullptr;

    auto f_pub = f_participant->create_publisher(f_qos, f_listener, f_mask);
    if (!f_pub) {
        LOG_ERROR_WITH_LOCATION() << "create publisher failed." << LOG_ENDL;
        dal_publisher_free(d_pub);
        return nullptr;
    }

    d_pub->handle_ = new DalPublisherImpl(f_pub, f_listener);
    return d_pub;
}

dal_ret_t dal_domain_participant_delete_publisher(dal_domain_participant_t* participant,
                                                  dal_publisher_t* pub)
{
    auto f_participant = reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_)
                             ->FastddsDomainParticipant();
    auto pub_impl = reinterpret_cast<DalPublisherImpl*>(pub->handle_);
    auto f_pub = pub_impl->FastddsPublisher();
    ReturnCode_t f_ret = f_participant->delete_publisher(f_pub);
    dal_ret_t d_ret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(f_ret);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return d_ret;
    }

    delete pub_impl;
    dal_publisher_free(pub);
    return DAL_RETCODE_OK;
}

// DATAWRITER
dal_datawriter_listener_t*
dal_create_datawriter_listener(dal_datawriter_listener_callbacks_t callbacks)
{
    dal_datawriter_listener_t* listener = dal_datawriter_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new DataWriterListenerImpl(callbacks);
    if (!listener->handle_) {
        LOG_ERROR() << "DataWriterListenerImpl memory allocation failed." << LOG_ENDL;
        dal_datawriter_listener_free(listener);
        return nullptr;
    }

    return listener;
}

dal_ret_t dal_delete_datawriter_listener(dal_datawriter_listener_t* listener)
{
    DataWriterListenerImpl* listener_impl =
        reinterpret_cast<DataWriterListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete datawriter listener because it's entity still exist."
                    << LOG_ENDL;
        return DAL_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    dal_datawriter_listener_free(listener);
    return DAL_RETCODE_OK;
}

dal_datawriter_t* dal_publisher_create_datawriter(dal_publisher_t* pub,
                                                  dal_topic_t* topic,
                                                  dal_datawriter_qos_t* qos,
                                                  dal_datawriter_listener_t* listener,
                                                  dal_status_mask_t mask)
{
    dal_ret_t d_ret = DAL_RETCODE_OK;
    dal_datawriter_t* d_writer = dal_datawriter_allocate();
    if (!d_writer) {
        LOG_ERROR_WITH_LOCATION() << "dal datawriter allocate failed." << LOG_ENDL;
        return nullptr;
    }

    if (!topic || !topic->handle_) {
        LOG_ERROR_WITH_LOCATION() << "topic is nullptr." << LOG_ENDL;
        dal_datawriter_free(d_writer);
        return nullptr;
    }

    if (!topic->type_support_impl_) {
        LOG_ERROR_WITH_LOCATION() << "topic type support is nullptr." << LOG_ENDL;
        dal_datawriter_free(d_writer);
        return nullptr;
    }
    d_writer->type_support_impl_ = topic->type_support_impl_;

    auto f_pub = reinterpret_cast<DalPublisherImpl*>(pub->handle_)->FastddsPublisher();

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
        d_ret = QosConverter::GetInstance()->ConvertDataWriterQosFromDalToFastdds(qos, &f_qos);
        if (DAL_RETCODE_OK != d_ret) {
            LOG_ERROR_WITH_LOCATION() << "convert datawriter qos failed." << LOG_ENDL;
            dal_datawriter_free(d_writer);
            return nullptr;
        }
    }
    f_qos.endpoint().history_memory_policy =
        eprosima::fastrtps::rtps::MemoryManagementPolicy::PREALLOCATED_WITH_REALLOC_MEMORY_MODE;

    StatusMask f_mask;
    d_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToFastdds(mask, &f_mask);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datawriter statusmask failed." << LOG_ENDL;
        dal_datawriter_free(d_writer);
        return nullptr;
    }

    DataWriterListenerImpl* f_listener =
        listener ? reinterpret_cast<DataWriterListenerImpl*>(listener->handle_) : nullptr;

    auto f_topic = reinterpret_cast<DalTopicImpl*>(topic->handle_)->FastddsTopic();
    auto f_writer = f_pub->create_datawriter(f_topic, f_qos, f_listener, f_mask);
    if (!f_writer) {
        LOG_ERROR_WITH_LOCATION() << "create datawriter failed." << LOG_ENDL;
        dal_datawriter_free(d_writer);
        return nullptr;
    }

    d_writer->handle_ = new DalDataWriterImpl(f_writer, f_listener);
    return d_writer;
}

dal_ret_t dal_publisher_delete_datawriter(dal_publisher_t* pub, dal_datawriter_t* writer)
{
    auto writer_impl = reinterpret_cast<DalDataWriterImpl*>(writer->handle_);
    auto f_writer = writer_impl->FastddsDataWriter();
    auto f_pub = reinterpret_cast<DalPublisherImpl*>(pub->handle_)->FastddsPublisher();

    ReturnCode_t f_ret = f_pub->delete_datawriter(f_writer);
    dal_ret_t d_ret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(f_ret);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete publisher failed." << LOG_ENDL;
        return d_ret;
    }

    delete writer_impl;
    dal_datawriter_free(writer);
    return DAL_RETCODE_OK;
}

dal_ret_t dal_datawriter_write(dal_datawriter_t* writer,
                               dal_data data,
                               dal_instance_handle_t handle = DAL_HANDLE_NIL)
{
    InstanceHandle_t f_handle;
    ReturnCode_t f_ret = DAL_RETCODE_OK;
    dal_ret_t d_ret = InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromDalToFastdds(
        &handle, &f_handle);
    if (DAL_RETCODE_OK != d_ret)
        return d_ret;

    auto f_writer = reinterpret_cast<DalDataWriterImpl*>(writer->handle_)->FastddsDataWriter();

    rmw_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = static_cast<void*>(data);
    sdata.impl = writer->type_support_impl_;

    f_ret = f_writer->write(&sdata, f_handle);
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(f_ret);
}

dal_ret_t dal_datawriter_write_with_params(dal_datawriter_t* writer,
                                           dal_data data,
                                           dal_write_params_t* write_params)
{
    WriteParams f_params;
    ReturnCode_t f_ret = DAL_RETCODE_OK;
    auto f_writer = reinterpret_cast<DalDataWriterImpl*>(writer->handle_)->FastddsDataWriter();

    WriteParamsConverter::GetInstance()->ConvertWriteParamsFromDalToFastdds(write_params,
                                                                            &f_params);
    rmw_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = static_cast<void*>(data);
    sdata.impl = writer->type_support_impl_;

    if (!f_writer->write(&sdata, f_params)) {
        f_ret = DAL_RETCODE_ERROR;
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(f_ret);
}

dal_guid_t dal_datawriter_get_guid(dal_datawriter_t* writer)
{
    dal_guid_t d_guid = {0};
    auto f_writer = reinterpret_cast<DalDataWriterImpl*>(writer->handle_)->FastddsDataWriter();
    auto f_guid = f_writer->guid();
    GuidConverter::GetInstance()->ConvertGuidFromFastddsToDal(&f_guid, &d_guid);
    return d_guid;
}
