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

#include "hmw_fastdds/listener_impl/DomainParticipantListenerImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_fastdds/utils/log.hpp"
#include "hmw_fastdds/utils/EntityMappingManager.hpp"

DomainParticipantListenerImpl::DomainParticipantListenerImpl(
    hmw_domain_participant_listener_callbacks_t callbacks)
{
    callbacks_ = callbacks;
    participant_monitor_callback_ = nullptr;
}

DomainParticipantListenerImpl::~DomainParticipantListenerImpl() {}

void DomainParticipantListenerImpl::on_inconsistent_topic(Topic* topic,
                                                          InconsistentTopicStatus status)
{
    if (callbacks_.on_inconsistent_topic == nullptr)
        return;

    hmw_topic_t* hmw_topic = EntityMappingManager::GetInstance()->GetTopic(topic);
    if (!hmw_topic) {
        LOG_ERROR() << "DomainParticipant on_inconsistent_topic - GetTopic failed." << LOG_ENDL;
        return;
    }

    hmw_inconsistent_topic_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromFastddsToHmw(&status,
                                                                                   &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_inconsistent_topic)(hmw_topic, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_liveliness_lost(DataWriter* writer,
                                                       const LivelinessLostStatus& status)
{
    if (callbacks_.on_liveliness_lost == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DomainParticipant on_liveliness_lost - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_liveliness_lost_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromFastddsToHmw(&status,
                                                                                &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_lost)(hmw_writer, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_offered_deadline_missed(
    DataWriter* writer, const OfferedDeadlineMissedStatus& status)
{
    if (callbacks_.on_offered_deadline_missed == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DomainParticipant on_offered_deadline_missed - GetDataWriter failed."
                    << LOG_ENDL;
        return;
    }

    hmw_offered_deadline_missed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromFastddsToHmw(&status,
                                                                                       &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_offered_deadline_missed)(hmw_writer, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_offered_incompatible_qos(
    DataWriter* writer, const OfferedIncompatibleQosStatus& status)
{
    if (callbacks_.on_offered_incompatible_qos == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DomainParticipant on_offered_incompatible_qos - GetDataWriter failed."
                    << LOG_ENDL;
        return;
    }

    hmw_offered_incompatible_qos_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromFastddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_offered_incompatible_qos)(hmw_writer, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_data_on_readers(Subscriber* sub)
{
    if (callbacks_.on_data_on_readers == nullptr)
        return;

    hmw_subscriber_t* hmw_sub = EntityMappingManager::GetInstance()->GetSubscriber(sub);
    if (!hmw_sub) {
        LOG_ERROR() << "DomainParticipant on_data_on_readers - GetSubscriber failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks_.data_;
    (callbacks_.on_data_on_readers)(hmw_sub, data);
}

void DomainParticipantListenerImpl::on_sample_lost(DataReader* reader,
                                                   const SampleLostStatus& status)
{
    if (callbacks_.on_sample_lost == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_sample_lost - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_sample_lost_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromFastddsToHmw(&status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_lost)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_data_available(DataReader* reader)
{
    if (callbacks_.on_data_available == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_data_available - GetDataReader failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks_.data_;
    (callbacks_.on_data_available)(hmw_reader, data);
}

void DomainParticipantListenerImpl::on_sample_rejected(DataReader* reader,
                                                       const SampleRejectedStatus& status)
{
    if (callbacks_.on_sample_rejected == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_sample_rejected - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_sample_rejected_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromFastddsToHmw(&status,
                                                                                &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_rejected)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_liveliness_changed(DataReader* reader,
                                                          const LivelinessChangedStatus& status)
{
    if (callbacks_.on_liveliness_changed == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_liveliness_changed - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_liveliness_changed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromFastddsToHmw(&status,
                                                                                   &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_changed)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_requested_deadline_missed(DataReader* reader,
                                                                 const DeadlineMissedStatus& status)
{
    if (callbacks_.on_requested_deadline_missed == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_requested_deadline_missed - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_requested_deadline_missed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromFastddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_deadline_missed)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_requested_incompatible_qos(
    DataReader* reader, const RequestedIncompatibleQosStatus& status)
{
    if (callbacks_.on_requested_incompatible_qos == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_requested_incompatible_qos - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_requested_incompatible_qos_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromFastddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_incompatible_qos)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_publication_matched(DataWriter* writer,
                                                           const PublicationMatchedStatus& info)
{
    if (callbacks_.on_publication_matched == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DomainParticipant on_publication_matched - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_publication_matched_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromFastddsToHmw(&info,
                                                                                    &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_publication_matched)(hmw_writer, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_subscription_matched(DataReader* reader,
                                                            const SubscriptionMatchedStatus& info)
{
    if (callbacks_.on_subscription_matched == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_subscription_matched - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_subscription_matched_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromFastddsToHmw(&info,
                                                                                     &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_subscription_matched)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::set_participant_monitor_callback(
    hmw_participant_monitor_callback callback)
{
    participant_monitor_callback_ = callback;
}

void DomainParticipantListenerImpl::set_participant_monitor_callback_data(void* data)
{
    participant_monitor_callback_data_ = data;
}

void DomainParticipantListenerImpl::on_participant_discovery(DomainParticipant* participant,
                                                             ParticipantDiscoveryInfo&& info)
{
    if (!participant_monitor_callback_)
        return;

    hmw_participant_monitor_info_t monitor_info;
    memset(&monitor_info, 0, sizeof(hmw_participant_monitor_info_t));

    auto status = info.status;
    switch (status) {
        case ParticipantDiscoveryInfo::DISCOVERED_PARTICIPANT:
            monitor_info.status = HMW_PARTICIPANT_ONLINE;
            break;
        case ParticipantDiscoveryInfo::REMOVED_PARTICIPANT:
            monitor_info.status = HMW_PARTICIPANT_OFFLINE_NORMALLY;
            break;
        case ParticipantDiscoveryInfo::DROPPED_PARTICIPANT:
            monitor_info.status = HMW_PARTICIPANT_OFFLINE_ABNORMALLY;
            break;
        default:
            break;
    }
    GuidConverter::GetInstance()->ConvertGuidFromFastddsToHmw(&(info.info.m_guid),
                                                              &(monitor_info.guid));

    SET_STRING(&(monitor_info.participant_name),
               info.info.m_participantName.c_str(),
               info.info.m_participantName.size());
    participant_monitor_callback_(&monitor_info, participant_monitor_callback_data_);
    RESET_STRING(&(monitor_info.participant_name));
}