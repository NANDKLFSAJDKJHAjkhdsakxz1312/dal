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

#include "dal_greenstonedds/listener_impl/DomainParticipantListenerImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalTopicImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalDataReaderImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalSubscriberImpl.hpp"
#include "dal_greenstonedds/utils/log.hpp"

using namespace dds::core::status;
using namespace dds::topic;
using namespace dds::sub;
using namespace dds::pub;
using namespace dds::domain;

DomainParticipantListenerImpl::DomainParticipantListenerImpl(
    dal_domain_participant_listener_callbacks_t callbacks)
{
    callbacks_ = callbacks;
    participant_monitor_callback_ = nullptr;
}

DomainParticipantListenerImpl::~DomainParticipantListenerImpl() {}

void DomainParticipantListenerImpl::on_inconsistent_topic(
    Topic_out topic, dds::core::status::InconsistentTopicStatus& status)
{
    if (callbacks_.on_inconsistent_topic == nullptr)
        return;

    dal_topic_t dal_topic;
    dal_inconsistent_topic_status_t dal_status;
    DalTopicImpl* topic_impl = new DalTopicImpl(topic, nullptr);
    if (!topic_impl) {
        LOG_ERROR() << "DalTopicImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_topic.handle_ = topic_impl;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromGsddsToDal(&status,
                                                                                 &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_inconsistent_topic)(&dal_topic, &dal_status, data);
    delete topic_impl;
}

void DomainParticipantListenerImpl::on_liveliness_lost(
    DataWriter_out dataWriter, dds::core::status::LivelinessLostStatus& status)
{
    if (callbacks_.on_liveliness_lost == nullptr)
        return;

    dal_datawriter_t dal_writer;
    dal_liveliness_lost_status_t dal_status;
    DalDataWriterImpl* writer_impl = new DalDataWriterImpl(dataWriter, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "DalDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromGsddsToDal(&status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_lost)(&dal_writer, &dal_status, data);
    delete writer_impl;
}

void DomainParticipantListenerImpl::on_offered_deadline_missed(
    DataWriter_out dataWriter, const dds::core::status::OfferedDeadlineMissedStatus& status)
{
    if (callbacks_.on_offered_deadline_missed == nullptr)
        return;

    dal_datawriter_t dal_writer;
    dal_offered_deadline_missed_status_t dal_status;
    DalDataWriterImpl* writer_impl = new DalDataWriterImpl(dataWriter, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "DalDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromGsddsToDal(&status,
                                                                                     &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_offered_deadline_missed)(&dal_writer, &dal_status, data);
    delete writer_impl;
}

void DomainParticipantListenerImpl::on_offered_incompatible_qos(
    DataWriter_out writer, const dds::core::status::OfferedIncompatibleQosStatus& status)
{
    if (callbacks_.on_offered_incompatible_qos == nullptr)
        return;

    dal_datawriter_t dal_writer;
    dal_offered_incompatible_qos_status_t dal_status;
    DalDataWriterImpl* writer_impl = new DalDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "DalDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromGsddsToDal(&status,
                                                                                      &dal_status);
    void* data = callbacks_.data_;
    (callbacks_.on_offered_incompatible_qos)(&dal_writer, &dal_status, data);
    delete writer_impl;
}

void DomainParticipantListenerImpl::on_data_on_readers(dds::sub::Subscriber_ptr subscriber)
{
    if (callbacks_.on_data_on_readers == nullptr)
        return;

    dal_subscriber_t dal_sub;
    DalSubscriberImpl* sub_impl = new DalSubscriberImpl(subscriber, nullptr);
    if (!sub_impl) {
        LOG_ERROR() << "DalSubscriberImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_sub.handle_ = sub_impl;
    void* data = callbacks_.data_;
    (callbacks_.on_data_on_readers)(&dal_sub, data);
    delete sub_impl;
}

void DomainParticipantListenerImpl::on_sample_lost(DataReader_out reader,
                                                   dds::core::status::SampleLostStatus& status)
{
    if (callbacks_.on_sample_lost == nullptr)
        return;

    dal_datareader_t dal_reader;
    dal_sample_lost_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromGsddsToDal(&status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_lost)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_data_available(DataReader_out reader)
{
    if (callbacks_.on_data_available == nullptr)
        return;

    dal_datareader_t dal_reader;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;

    void* data = callbacks_.data_;
    (callbacks_.on_data_available)(&dal_reader, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_sample_rejected(
    DataReader_out reader, dds::core::status::SampleRejectedStatus& status)
{
    if (callbacks_.on_sample_rejected == nullptr)
        return;

    dal_datareader_t dal_reader;
    dal_sample_rejected_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromGsddsToDal(&status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_rejected)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_liveliness_changed(
    DataReader_out reader, dds::core::status::LivelinessChangedStatus& status)
{
    if (callbacks_.on_liveliness_changed == nullptr)
        return;

    dal_datareader_t dal_reader;
    dal_liveliness_changed_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromGsddsToDal(&status,
                                                                                 &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_changed)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_requested_deadline_missed(
    DataReader_out reader, dds::core::status::RequestedDeadlineMissedStatus& status)
{
    if (callbacks_.on_requested_deadline_missed == nullptr)
        return;

    dal_datareader_t dal_reader;
    dal_requested_deadline_missed_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromGsddsToDal(&status,
                                                                                       &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_deadline_missed)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_requested_incompatible_qos(
    DataReader_out reader, dds::core::status::RequestedIncompatibleQosStatus& status)
{
    if (callbacks_.on_requested_incompatible_qos == nullptr)
        return;

    dal_datareader_t dal_reader;
    dal_requested_incompatible_qos_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromGsddsToDal(
        &status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_incompatible_qos)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_publication_matched(
    DataWriter_out writer, const dds::core::status::PublicationMatchedStatus& status)
{
    if (callbacks_.on_publication_matched == nullptr)
        return;

    dal_datawriter_t dal_writer;
    dal_publication_matched_status_t dal_status;
    DalDataWriterImpl* writer_impl = new DalDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "DalDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromGsddsToDal(&status,
                                                                                  &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_publication_matched)(&dal_writer, &dal_status, data);
    delete writer_impl;
}

void DomainParticipantListenerImpl::on_subscription_matched(
    DataReader_out reader, dds::core::status::SubscriptionMatchedStatus& status)
{
    if (callbacks_.on_subscription_matched == nullptr)
        return;

    dal_datareader_t dal_reader;
    dal_subscription_matched_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromGsddsToDal(&status,
                                                                                   &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_subscription_matched)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_participant_matched(
    dds::domain::DomainParticipant_ptr participant, dds::domain::RemoteParticipantInfo& remoteInfo)
{
    if (!participant_monitor_callback_)
        return;

    dal_participant_monitor_info_t monitor_info;
    memset(&monitor_info, 0, sizeof(dal_participant_monitor_info_t));

    auto status = remoteInfo.mStatus;
    switch (status) {
        case dds::domain::RemoteParticipantStatus::ONLINE:
            monitor_info.status = DAL_PARTICIPANT_ONLINE;
            break;
        case dds::domain::RemoteParticipantStatus::OFFLINE:
            monitor_info.status = DAL_PARTICIPANT_OFFLINE_ABNORMALLY;
            break;
        default:
            break;
    }

    auto g_guid = GuidConverter::GetInstance()->FetchGuidFromInstanceHandle(
        participant->get_instance_handle());
    monitor_info.guid = GuidConverter::GetInstance()->ConvertGuidFromGsddsToDal(g_guid);

    monitor_info.participant_name = DEFAULT_STRING;
    participant_monitor_callback_(&monitor_info, participant_monitor_callback_data_);
}

void DomainParticipantListenerImpl::set_participant_monitor_callback(
        dal_participant_monitor_callback callback)
{
    participant_monitor_callback_ = callback;
}

void DomainParticipantListenerImpl::set_participant_monitor_callback_data(void* data)
{
    participant_monitor_callback_data_ = data;
}