/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#include "hmw_greenstonedds/listener_impl/DomainParticipantListenerImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_greenstonedds/utils/log.hpp"

using namespace dds::core::status;
using namespace dds::topic;
using namespace dds::sub;
using namespace dds::pub;
using namespace dds::domain;

DomainParticipantListenerImpl::DomainParticipantListenerImpl(
    hmw_domain_participant_listener_callbacks_t callbacks)
{
    callbacks_ = callbacks;
    participant_monitor_callback_ = nullptr;
}

DomainParticipantListenerImpl::~DomainParticipantListenerImpl() {}

void DomainParticipantListenerImpl::on_inconsistent_topic(Topic_out topic,dds::core::status::InconsistentTopicStatus &status)
{
    if (callbacks_.on_inconsistent_topic == nullptr)
        return;

    hmw_topic_t hmw_topic;
    hmw_inconsistent_topic_status_t hmw_status;
    HmwTopicImpl* topic_impl = new HmwTopicImpl(topic, nullptr);
    if (!topic_impl) {
        LOG_ERROR() << "HmwTopicImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_topic.handle_ = topic_impl;
    StatusConverter::GetInstance()
        ->ConvertInconsistentTopicStatusFromGsddsToHmw(&status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_inconsistent_topic)(&hmw_topic, &hmw_status, data);
    delete topic_impl;
}

void DomainParticipantListenerImpl::on_liveliness_lost(DataWriter_out dataWriter, dds::core::status::LivelinessLostStatus &status)
{
    if (callbacks_.on_liveliness_lost == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_liveliness_lost_status_t hmw_status;
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(dataWriter, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromGsddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_lost)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

void DomainParticipantListenerImpl::on_offered_deadline_missed(DataWriter_out dataWriter, const dds::core::status::OfferedDeadlineMissedStatus& status)
{
    if (callbacks_.on_offered_deadline_missed == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_offered_deadline_missed_status_t hmw_status;
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(dataWriter, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()
        ->ConvertOfferedDeadlineMissedStatusFromGsddsToHmw(&status,
                                                             &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_offered_deadline_missed)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

void DomainParticipantListenerImpl::on_offered_incompatible_qos(DataWriter_out writer, const dds::core::status::OfferedIncompatibleQosStatus& status)
{
    if (callbacks_.on_offered_incompatible_qos == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_offered_incompatible_qos_status_t hmw_status;
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()
        ->ConvertOfferedIncompatibleQosStatusFromGsddsToHmw(&status,
                                                              &hmw_status);
    void* data = callbacks_.data_;
    (callbacks_.on_offered_incompatible_qos)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

void DomainParticipantListenerImpl::on_data_on_readers(dds::sub::Subscriber_ptr subscriber)
{
    if (callbacks_.on_data_on_readers == nullptr)
        return;

    hmw_subscriber_t hmw_sub;
    HmwSubscriberImpl* sub_impl = new HmwSubscriberImpl(subscriber, nullptr);
    if (!sub_impl) {
        LOG_ERROR() << "HmwSubscriberImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_sub.handle_ = sub_impl;
    void* data = callbacks_.data_;
    (callbacks_.on_data_on_readers)(&hmw_sub, data);
    delete sub_impl;
}

void DomainParticipantListenerImpl::on_sample_lost(DataReader_out reader, dds::core::status::SampleLostStatus &status)
{
    if (callbacks_.on_sample_lost == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_sample_lost_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromGsddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_lost)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_data_available(DataReader_out reader)
{
    if (callbacks_.on_data_available == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;

    void* data = callbacks_.data_;
    (callbacks_.on_data_available)(&hmw_reader, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_sample_rejected(DataReader_out reader, dds::core::status::SampleRejectedStatus &status)
{
    if (callbacks_.on_sample_rejected == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_sample_rejected_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromGsddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_rejected)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_liveliness_changed(DataReader_out reader, dds::core::status::LivelinessChangedStatus &status)
{
    if (callbacks_.on_liveliness_changed == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_liveliness_changed_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()
        ->ConvertLivelinessChangedStatusFromGsddsToHmw(&status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_changed)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_requested_deadline_missed(DataReader_out reader, dds::core::status::RequestedDeadlineMissedStatus &status)
{
    if (callbacks_.on_requested_deadline_missed == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_requested_deadline_missed_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()
        ->ConvertRequestedDeadlineMissedStatusFromGsddsToHmw(&status,
                                                               &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_deadline_missed)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_requested_incompatible_qos(DataReader_out reader, dds::core::status::RequestedIncompatibleQosStatus &status)
{
    if (callbacks_.on_requested_incompatible_qos == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_requested_incompatible_qos_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()
        ->ConvertRequestedIncompatibleQosStatusFromGsddsToHmw(&status,
                                                                &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_incompatible_qos)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::on_publication_matched(DataWriter_out writer, const dds::core::status::PublicationMatchedStatus& status)
{
    if (callbacks_.on_publication_matched == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_publication_matched_status_t hmw_status;
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()
        ->ConvertPublicationMatchedStatusFromGsddsToHmw(&status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_publication_matched)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

void DomainParticipantListenerImpl::on_subscription_matched(DataReader_out reader, dds::core::status::SubscriptionMatchedStatus &status)
{
    if (callbacks_.on_subscription_matched == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_subscription_matched_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed."
                    << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()
        ->ConvertSubscriptionMatchedStatusFromGsddsToHmw(&status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_subscription_matched)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void DomainParticipantListenerImpl::set_participant_monitor_callback(
    hmw_participant_monitor_callback callback)
{
    participant_monitor_callback_ = callback;
}

void DomainParticipantListenerImpl::set_participant_monitor_callback_data(
    void* data)
{
    participant_monitor_callback_data_ = data;
}

// SWIFT doesn't have "ParticipantDiscoveryInfo"
// void DomainParticipantListenerImpl::on_participant_discovery(
//     DomainParticipant* participant, ParticipantDiscoveryInfo&& info)
// {
//     if (!participant_monitor_callback_)
//         return;

//     hmw_participant_monitor_info_t monitor_info;
//     memset(&monitor_info, 0, sizeof(hmw_participant_monitor_info_t));

//     auto status = info.status;
//     switch (status) {
//         case ParticipantDiscoveryInfo::DISCOVERED_PARTICIPANT:
//             monitor_info.status = HMW_PARTICIPANT_ONLINE;
//             break;
//         case ParticipantDiscoveryInfo::REMOVED_PARTICIPANT:
//             monitor_info.status = HMW_PARTICIPANT_OFFLINE_NORMALLY;
//             break;
//         case ParticipantDiscoveryInfo::DROPPED_PARTICIPANT:
//             monitor_info.status = HMW_PARTICIPANT_OFFLINE_ABNORMALLY;
//             break;
//         default: break;
//     }
//     monitor_info.guid =
//         GuidConverter::GetInstance()->ConvertGuidFromGsddsToHmw(
//             info.info.m_guid);
//     SET_STRING(&(monitor_info.participant_name),
//                info.info.m_participantName.c_str(),
//                info.info.m_participantName.size());

//     participant_monitor_callback_(&monitor_info,
//                                   participant_monitor_callback_data_);
//     RESET_STRING(&(monitor_info.participant_name));
// }