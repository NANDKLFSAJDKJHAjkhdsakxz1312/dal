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

#include "dal_fastdds/listener_impl/DomainParticipantListenerImpl.hpp"
#include "dal_fastdds/entity_impl/DalTopicImpl.hpp"
#include "dal_fastdds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_fastdds/entity_impl/DalDataReaderImpl.hpp"
#include "dal_fastdds/entity_impl/DalSubscriberImpl.hpp"
#include "dal_fastdds/utils/log.hpp"
#include "dal_fastdds/utils/EntityMappingManager.hpp"

DomainParticipantListenerImpl::DomainParticipantListenerImpl(
    dal_domain_participant_listener_callbacks_t callbacks)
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

    dal_topic_t* dal_topic = EntityMappingManager::GetInstance()->GetTopic(topic);
    if (!dal_topic) {
        LOG_ERROR() << "DomainParticipant on_inconsistent_topic - GetTopic failed." << LOG_ENDL;
        return;
    }

    dal_inconsistent_topic_status_t dal_status;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromFastddsToDal(&status,
                                                                                   &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_inconsistent_topic)(dal_topic, &dal_status, data);
}

void DomainParticipantListenerImpl::on_liveliness_lost(DataWriter* writer,
                                                       const LivelinessLostStatus& status)
{
    if (callbacks_.on_liveliness_lost == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!dal_writer) {
        LOG_ERROR() << "DomainParticipant on_liveliness_lost - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    dal_liveliness_lost_status_t dal_status;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromFastddsToDal(&status,
                                                                                &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_lost)(dal_writer, &dal_status, data);
}

void DomainParticipantListenerImpl::on_offered_deadline_missed(
    DataWriter* writer, const OfferedDeadlineMissedStatus& status)
{
    if (callbacks_.on_offered_deadline_missed == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!dal_writer) {
        LOG_ERROR() << "DomainParticipant on_offered_deadline_missed - GetDataWriter failed."
                    << LOG_ENDL;
        return;
    }

    dal_offered_deadline_missed_status_t dal_status;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromFastddsToDal(&status,
                                                                                       &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_offered_deadline_missed)(dal_writer, &dal_status, data);
}

void DomainParticipantListenerImpl::on_offered_incompatible_qos(
    DataWriter* writer, const OfferedIncompatibleQosStatus& status)
{
    if (callbacks_.on_offered_incompatible_qos == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!dal_writer) {
        LOG_ERROR() << "DomainParticipant on_offered_incompatible_qos - GetDataWriter failed."
                    << LOG_ENDL;
        return;
    }

    dal_offered_incompatible_qos_status_t dal_status;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromFastddsToDal(
        &status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_offered_incompatible_qos)(dal_writer, &dal_status, data);
}

void DomainParticipantListenerImpl::on_data_on_readers(Subscriber* sub)
{
    if (callbacks_.on_data_on_readers == nullptr)
        return;

    dal_subscriber_t* dal_sub = EntityMappingManager::GetInstance()->GetSubscriber(sub);
    if (!dal_sub) {
        LOG_ERROR() << "DomainParticipant on_data_on_readers - GetSubscriber failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks_.data_;
    (callbacks_.on_data_on_readers)(dal_sub, data);
}

void DomainParticipantListenerImpl::on_sample_lost(DataReader* reader,
                                                   const SampleLostStatus& status)
{
    if (callbacks_.on_sample_lost == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "DomainParticipant on_sample_lost - GetDataReader failed." << LOG_ENDL;
        return;
    }

    dal_sample_lost_status_t dal_status;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromFastddsToDal(&status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_lost)(dal_reader, &dal_status, data);
}

void DomainParticipantListenerImpl::on_data_available(DataReader* reader)
{
    if (callbacks_.on_data_available == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "DomainParticipant on_data_available - GetDataReader failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks_.data_;
    (callbacks_.on_data_available)(dal_reader, data);
}

void DomainParticipantListenerImpl::on_sample_rejected(DataReader* reader,
                                                       const SampleRejectedStatus& status)
{
    if (callbacks_.on_sample_rejected == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "DomainParticipant on_sample_rejected - GetDataReader failed." << LOG_ENDL;
        return;
    }

    dal_sample_rejected_status_t dal_status;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromFastddsToDal(&status,
                                                                                &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_rejected)(dal_reader, &dal_status, data);
}

void DomainParticipantListenerImpl::on_liveliness_changed(DataReader* reader,
                                                          const LivelinessChangedStatus& status)
{
    if (callbacks_.on_liveliness_changed == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "DomainParticipant on_liveliness_changed - GetDataReader failed." << LOG_ENDL;
        return;
    }

    dal_liveliness_changed_status_t dal_status;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromFastddsToDal(&status,
                                                                                   &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_changed)(dal_reader, &dal_status, data);
}

void DomainParticipantListenerImpl::on_requested_deadline_missed(DataReader* reader,
                                                                 const DeadlineMissedStatus& status)
{
    if (callbacks_.on_requested_deadline_missed == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "DomainParticipant on_requested_deadline_missed - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    dal_requested_deadline_missed_status_t dal_status;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromFastddsToDal(
        &status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_deadline_missed)(dal_reader, &dal_status, data);
}

void DomainParticipantListenerImpl::on_requested_incompatible_qos(
    DataReader* reader, const RequestedIncompatibleQosStatus& status)
{
    if (callbacks_.on_requested_incompatible_qos == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "DomainParticipant on_requested_incompatible_qos - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    dal_requested_incompatible_qos_status_t dal_status;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromFastddsToDal(
        &status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_incompatible_qos)(dal_reader, &dal_status, data);
}

void DomainParticipantListenerImpl::on_publication_matched(DataWriter* writer,
                                                           const PublicationMatchedStatus& info)
{
    if (callbacks_.on_publication_matched == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!dal_writer) {
        LOG_ERROR() << "DomainParticipant on_publication_matched - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    dal_publication_matched_status_t dal_status;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromFastddsToDal(&info,
                                                                                    &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_publication_matched)(dal_writer, &dal_status, data);
}

void DomainParticipantListenerImpl::on_subscription_matched(DataReader* reader,
                                                            const SubscriptionMatchedStatus& info)
{
    if (callbacks_.on_subscription_matched == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "DomainParticipant on_subscription_matched - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    dal_subscription_matched_status_t dal_status;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromFastddsToDal(&info,
                                                                                     &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_subscription_matched)(dal_reader, &dal_status, data);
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

void DomainParticipantListenerImpl::on_participant_discovery(DomainParticipant* participant,
                                                             ParticipantDiscoveryInfo&& info)
{
    if (!participant_monitor_callback_)
        return;

    dal_participant_monitor_info_t monitor_info;
    memset(&monitor_info, 0, sizeof(dal_participant_monitor_info_t));

    auto status = info.status;
    switch (status) {
        case ParticipantDiscoveryInfo::DISCOVERED_PARTICIPANT:
            monitor_info.status = DAL_PARTICIPANT_ONLINE;
            break;
        case ParticipantDiscoveryInfo::REMOVED_PARTICIPANT:
            monitor_info.status = DAL_PARTICIPANT_OFFLINE_NORMALLY;
            break;
        case ParticipantDiscoveryInfo::DROPPED_PARTICIPANT:
            monitor_info.status = DAL_PARTICIPANT_OFFLINE_ABNORMALLY;
            break;
        default:
            break;
    }
    GuidConverter::GetInstance()->ConvertGuidFromFastddsToDal(&(info.info.m_guid),
                                                              &(monitor_info.guid));

    SET_STRING(&(monitor_info.participant_name),
               info.info.m_participantName.c_str(),
               info.info.m_participantName.size());
    participant_monitor_callback_(&monitor_info, participant_monitor_callback_data_);
    RESET_STRING(&(monitor_info.participant_name));
}