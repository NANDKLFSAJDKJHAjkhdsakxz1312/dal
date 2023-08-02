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
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"
#include "hmw_rticonnextdds/converter/StatusMaskConverter.hpp"
#include "hmw_rticonnextdds/converter/RetTypeConverter.hpp"
#include "hmw_rticonnextdds/converter/QosConverter.hpp"
#include "hmw_rticonnextdds/converter/RetTypeConverter.hpp"
#include "hmw_rticonnextdds/converter/DataConverter.hpp"
#include "hmw_rticonnextdds/converter/SampleInfoConverter.hpp"
#include "hmw_rticonnextdds/converter/GuidConverter.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_rticonnextdds/listener_impl/SubscriberListenerImpl.hpp"
#include "hmw_rticonnextdds/listener_impl/DataReaderListenerImpl.hpp"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/type_support/RtiTypeSupportImpl.hpp"
#include "hmw_rticonnextdds/utils/EntityMappingManager.hpp"

#include "rmw_connextdds/type_support.hpp"
#include "rmw_connextdds/typecode.hpp"
#include "rmw_connextdds/dds_api.hpp"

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

    DDS_DomainParticipant* r_participant =
        (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
            ->RtiddsDomainParticipant();
    if (r_participant < 0) {
        LOG_ERROR() << "rtidds participant is invalid." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    DDS_SubscriberQos* r_qos = new DDS_SubscriberQos();
    DDS_DomainParticipant_get_default_subscriber_qos(r_participant, r_qos);
    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromHmwToRtidds(qos, r_qos);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber qos failed." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    DDS_StatusMask r_mask = DDS_STATUS_MASK_NONE;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToRtidds(mask, &r_mask);
    if (HMW_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert status mask failed." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    SubscriberListenerImpl* r_listener_impl =
        listener ? reinterpret_cast<SubscriberListenerImpl*>(listener->handle_) : nullptr;

    // DDSSubscriber* r_sub = r_participant->create_subscriber(*r_qos, r_listener_impl, r_mask);
    DDS_Subscriber* r_sub = DDS_DomainParticipant_create_subscriber(
        r_participant, r_qos, r_listener_impl ? r_listener_impl->getListener() : NULL, r_mask);

    delete r_qos;
    if (!r_sub) {
        LOG_ERROR_WITH_LOCATION() << "create subscriber failed." << LOG_ENDL;
        hmw_subscriber_free(h_sub);
        return nullptr;
    }

    h_sub->handle_ = new HmwSubscriberImpl(r_sub, r_listener_impl);

    return h_sub;
}

hmw_ret_t hmw_domain_participant_delete_subscriber(hmw_domain_participant_t* participant,
                                                   hmw_subscriber_t* sub)
{
    auto participant_impl = reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_);
    auto sub_impl = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_);
    // participant_impl->RtiddsDomainParticipant()->delete_subscriber(sub_impl->RtiddsSubscriber());

    DDS_ReturnCode_t ret = DDS_DomainParticipant_delete_subscriber(
        participant_impl->RtiddsDomainParticipant(), sub_impl->RtiddsSubscriber());
    if (ret != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete subscriber failed." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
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

    DDS_Subscriber* r_sub = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_)->RtiddsSubscriber();
    if (!r_sub) {
        LOG_ERROR() << "rtidds participant is invalid." << LOG_ENDL;
        hmw_datareader_free(h_reader);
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

    DDS_Topic* r_topic = reinterpret_cast<HmwTopicImpl*>(topic_desc->handle_)->RtiddsTopic();
    if (r_topic < 0) {
        LOG_ERROR() << "rtidds topic is invalid." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    DDS_DataReaderQos* r_qos = new DDS_DataReaderQos();
    DDS_Subscriber_get_default_datareader_qos(r_sub, r_qos);
    h_ret = QosConverter::GetInstance()->ConvertDataReaderQosFromHmwToRtidds(qos, r_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader qos failed." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    DDS_StatusMask r_mask = DDS_STATUS_MASK_NONE;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToRtidds(mask, &r_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader qos failed." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    DataReaderListenerImpl* r_listener_impl =
        listener ? reinterpret_cast<DataReaderListenerImpl*>(listener->handle_) : nullptr;

    DDS_TopicDescription* topicDesc = DDS_Topic_as_topicdescription(r_topic);
    // Rti_T_DataReader* r_reader =
    //     (Rti_T_DataReader*)(r_sub->create_datareader(r_topic, *r_qos, nullptr, r_mask));

    DDS_DataReader* r_reader = DDS_Subscriber_create_datareader(
        r_sub, topicDesc, r_qos, r_listener_impl ? r_listener_impl->getListener() : NULL, r_mask);

    delete r_qos;
    if (!r_reader) {
        LOG_ERROR_WITH_LOCATION() << "create datareader failed." << LOG_ENDL;
        hmw_datareader_free(h_reader);
        return nullptr;
    }

    EntityMappingManager::GetInstance()->AddDataReader(r_reader, h_reader);
    h_reader->handle_ = new HmwDataReaderImpl(r_reader, r_listener_impl);

    return h_reader;
}

hmw_ret_t hmw_subscriber_delete_datareader(hmw_subscriber_t* sub, hmw_datareader_t* reader)
{
    auto sub_impl = reinterpret_cast<HmwSubscriberImpl*>(sub->handle_);
    auto reader_impl = reinterpret_cast<HmwDataReaderImpl*>(reader->handle_);
    auto r_reader = reader_impl->RtiDataReader();
    // sub_impl->RtiddsSubscriber()->delete_datareader(reader_impl->RtiDataReader());

    DDS_ReturnCode_t ret = DDS_Subscriber_delete_datareader(sub_impl->RtiddsSubscriber(), r_reader);
    if (ret != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete datareader failed." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    EntityMappingManager::GetInstance()->RemoveDataReader(r_reader);

    delete reader_impl;
    hmw_datareader_free(reader);
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_datareader_read_next_sample(hmw_datareader_t* reader,
                                          hmw_data data,
                                          hmw_sample_info_t* h_sample_info)
{
    if (!reader || !reader->handle_) {
        LOG_ERROR_WITH_LOCATION() << "datareader is nullptr." << LOG_ENDL;
        return HMW_RETCODE_BAD_PARAMETER;
    }

    DDS_DataReader* r_reader =
        reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->RtiDataReader();

    const RtiTypeSupportImpl* tsImpl =
        reinterpret_cast<const RtiTypeSupportImpl*>(reader->type_support_impl_);
    RMW_Connext_MessageTypeSupport* ts = tsImpl->cxtMsgTs_;

    void* ros_message = data;
    void** data_buffer = nullptr;
    DDS_SampleInfoSeq loan_info;
    DDS_Boolean is_loan = DDS_BOOLEAN_TRUE;
    DDS_Long data_len = 0;
    RMW_Connext_UntypedSampleSeq loan_data;

    DDS_ReturnCode_t r_ret = DDS_DataReader_read_or_take_instance_untypedI(r_reader,
                                                                           &is_loan,
                                                                           &data_buffer,
                                                                           &data_len,
                                                                           &loan_info,
                                                                           0,
                                                                           0,
                                                                           DDS_BOOLEAN_TRUE,
                                                                           NULL,
                                                                           1,
                                                                           1,
                                                                           &DDS_HANDLE_NIL,
                                                                           NULL,
                                                                           DDS_ANY_SAMPLE_STATE,
                                                                           DDS_ANY_VIEW_STATE,
                                                                           DDS_ANY_INSTANCE_STATE,
                                                                           DDS_BOOLEAN_FALSE);
    if (DDS_RETCODE_OK != r_ret) {
        if (DDS_RETCODE_NO_DATA != r_ret) {
            LOG_ERROR_WITH_LOCATION() << "read_or_take_instance_untypedI fail." << LOG_ENDL;
            return HMW_RETCODE_ERROR;
        }
    }
    RMW_Connext_MessagePtrSeq_loan_contiguous(
        &loan_data, reinterpret_cast<RMW_Connext_Message**>(data_buffer), data_len, data_len);

    RMW_Connext_Message* msg = reinterpret_cast<RMW_Connext_Message*>(
        DDS_UntypedSampleSeq_get_reference(&loan_data, static_cast<uint32_t>(0)));
    DDS_SampleInfo* r_sampleInfo =
        DDS_SampleInfoSeq_get_reference(&loan_info, static_cast<uint32_t>(0));

    size_t deserialized_size = 0;
    if (r_sampleInfo->valid_data) {
        ts->deserialize(ros_message, &msg->data_buffer, deserialized_size);
    }

    if (r_ret == DDS_RETCODE_OK && r_sampleInfo->valid_data) {
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromRtiddsToHmw(h_sample_info,
                                                                             r_sampleInfo);
        return HMW_RETCODE_OK;
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromRtiddsToHmw(r_ret);
}

hmw_ret_t hmw_datareader_take_next_sample(hmw_datareader_t* reader,
                                          hmw_data data,
                                          hmw_sample_info_t* h_sample_info)
{
    if (!reader || !reader->handle_) {
        LOG_ERROR_WITH_LOCATION() << "datareader is nullptr." << LOG_ENDL;
        return HMW_RETCODE_BAD_PARAMETER;
    }

    DDS_DataReader* r_reader =
        reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->RtiDataReader();

    const RtiTypeSupportImpl* tsImpl =
        reinterpret_cast<const RtiTypeSupportImpl*>(reader->type_support_impl_);
    RMW_Connext_MessageTypeSupport* ts = tsImpl->cxtMsgTs_;

    void* ros_message = data;
    void** data_buffer = nullptr;
    DDS_SampleInfoSeq loan_info;
    DDS_Boolean is_loan = DDS_BOOLEAN_TRUE;
    DDS_Long data_len = 0;
    RMW_Connext_UntypedSampleSeq loan_data;

    DDS_ReturnCode_t r_ret = DDS_DataReader_read_or_take_instance_untypedI(r_reader,
                                                                           &is_loan,
                                                                           &data_buffer,
                                                                           &data_len,
                                                                           &loan_info,
                                                                           0,
                                                                           0,
                                                                           DDS_BOOLEAN_TRUE,
                                                                           NULL,
                                                                           1,
                                                                           1,
                                                                           &DDS_HANDLE_NIL,
                                                                           NULL,
                                                                           DDS_ANY_SAMPLE_STATE,
                                                                           DDS_ANY_VIEW_STATE,
                                                                           DDS_ANY_INSTANCE_STATE,
                                                                           DDS_BOOLEAN_TRUE);
    if (DDS_RETCODE_OK != r_ret) {
        if (DDS_RETCODE_NO_DATA != r_ret) {
            LOG_ERROR_WITH_LOCATION() << "read_or_take_instance_untypedI fail." << LOG_ENDL;
            return HMW_RETCODE_ERROR;
        }
    }
    RMW_Connext_MessagePtrSeq_loan_contiguous(
        &loan_data, reinterpret_cast<RMW_Connext_Message**>(data_buffer), data_len, data_len);

    RMW_Connext_Message* msg = reinterpret_cast<RMW_Connext_Message*>(
        DDS_UntypedSampleSeq_get_reference(&loan_data, static_cast<uint32_t>(0)));
    DDS_SampleInfo* r_sampleInfo =
        DDS_SampleInfoSeq_get_reference(&loan_info, static_cast<uint32_t>(0));

    size_t deserialized_size = 0;
    if (r_sampleInfo->valid_data) {
        ts->deserialize(ros_message, &msg->data_buffer, deserialized_size);
    }

    if (r_ret == DDS_RETCODE_OK && r_sampleInfo->valid_data) {
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromRtiddsToHmw(h_sample_info,
                                                                             r_sampleInfo);
        return HMW_RETCODE_OK;
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromRtiddsToHmw(r_ret);
}

hmw_guid_t hmw_datareader_get_guid(hmw_datareader_t* reader)
{
    hmw_guid_t h_guid = {0};
    DDS_GUID_t r_guid;

    DDS_DataReader* r_reader =
        reinterpret_cast<HmwDataReaderImpl*>(reader->handle_)->RtiDataReader();
    // DDS_InstanceHandle_t r_ins_handle = r_reader->get_instance_handle();
    DDS_InstanceHandle_t r_ins_handle =
        DDS_Entity_get_instance_handle(DDS_DomainParticipant_as_entity(r_reader));

    memcpy(r_guid.value, r_ins_handle.keyHash.value, DDS_GUID_LENGTH);
    GuidConverter::GetInstance()->ConvertGuidFromRtiddsToHmw(&r_guid, &h_guid);
    return h_guid;
}
