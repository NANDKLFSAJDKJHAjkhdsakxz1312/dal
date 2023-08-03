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

#include "hmw_rticonnextdds/listener_impl/DomainParticipantListenerImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/utils/EntityMappingManager.hpp"

void on_publication_matched_dummy2(void* listener_data,
                                   DDS_DataWriter* writer,
                                   const DDS_PublicationMatchedStatus* status)
{
}

void on_subscription_matched_dummy2(void* listener_data,
                                    DDS_DataReader* reader,
                                    const DDS_SubscriptionMatchedStatus* status)
{
}

void on_inconsistent_topic_dummy2(void* listener_data,
                                  DDS_Topic* topic,
                                  const DDS_InconsistentTopicStatus* status)
{
}

void on_liveliness_lost_dummy2(void* listener_data,
                               DDS_DataWriter* writer,
                               const DDS_LivelinessLostStatus* status)
{
}

void on_offered_deadline_missed_dummy2(void* listener_data,
                                       DDS_DataWriter* writer,
                                       const DDS_OfferedDeadlineMissedStatus* status)
{
}

void on_offered_incompatible_qos_dummy2(void* listener_data,
                                        DDS_DataWriter* writer,
                                        const DDS_OfferedIncompatibleQosStatus* status)
{
}

void on_data_on_readers_dummy2(void* listener_data, DDS_Subscriber* sub) {}

void on_sample_lost_dummy2(void* listener_data,
                           DDS_DataReader* reader,
                           const DDS_SampleLostStatus* status)
{
}

void on_data_available_dummy2(void* listener_data, DDS_DataReader* reader) {}

void on_sample_rejected_dummy2(void* listener_data,
                               DDS_DataReader* reader,
                               const DDS_SampleRejectedStatus* status)
{
}

void on_liveliness_changed_dummy2(void* listener_data,
                                  DDS_DataReader* reader,
                                  const DDS_LivelinessChangedStatus* status)
{
}

void on_requested_deadline_missed_dummy2(void* listener_data,
                                         DDS_DataReader* reader,
                                         const DDS_RequestedDeadlineMissedStatus* status)
{
}

void on_requested_incompatible_qos_dummy2(void* listener_data,
                                          DDS_DataReader* reader,
                                          const DDS_RequestedIncompatibleQosStatus* status)
{
}

DomainParticipantListenerImpl::DomainParticipantListenerImpl(
    hmw_domain_participant_listener_callbacks_t callbacks)
{
    this->callbacks_ = callbacks;
    participant_monitor_callback_ = nullptr;
    this->rti_partcipant_listener_ = new DDS_DomainParticipantListener();
    *(this->rti_partcipant_listener_) = DDS_DomainParticipantListener_INITIALIZER;

    if (callbacks.on_inconsistent_topic != nullptr) {
        this->rti_partcipant_listener_->as_topiclistener.on_inconsistent_topic =
            DomainParticipantListenerImpl::on_inconsistent_topic;
    } else {
        this->rti_partcipant_listener_->as_topiclistener.on_inconsistent_topic =
            DomainParticipantListenerImpl::on_inconsistent_topic_dummy;
    }

    if (callbacks.on_publication_matched != nullptr) {
        this->rti_partcipant_listener_->as_publisherlistener.as_datawriterlistener
            .on_publication_matched = DomainParticipantListenerImpl::on_publication_matched;
    } else {
        this->rti_partcipant_listener_->as_publisherlistener.as_datawriterlistener
            .on_publication_matched = DomainParticipantListenerImpl::on_publication_matched_dummy;
    }

    if (callbacks.on_liveliness_lost != nullptr) {
        this->rti_partcipant_listener_->as_publisherlistener.as_datawriterlistener
            .on_liveliness_lost = DomainParticipantListenerImpl::on_liveliness_lost;
    } else {
        this->rti_partcipant_listener_->as_publisherlistener.as_datawriterlistener
            .on_liveliness_lost = DomainParticipantListenerImpl::on_liveliness_lost_dummy;
    }

    if (callbacks.on_offered_deadline_missed != nullptr) {
        this->rti_partcipant_listener_->as_publisherlistener.as_datawriterlistener
            .on_offered_deadline_missed = DomainParticipantListenerImpl::on_offered_deadline_missed;
    } else {
        this->rti_partcipant_listener_->as_publisherlistener.as_datawriterlistener
            .on_offered_deadline_missed =
            DomainParticipantListenerImpl::on_offered_deadline_missed_dummy;
    }

    if (callbacks.on_offered_incompatible_qos != nullptr) {
        this->rti_partcipant_listener_->as_publisherlistener.as_datawriterlistener
            .on_offered_incompatible_qos =
            DomainParticipantListenerImpl::on_offered_incompatible_qos;
    } else {
        this->rti_partcipant_listener_->as_publisherlistener.as_datawriterlistener
            .on_offered_incompatible_qos =
            DomainParticipantListenerImpl::on_offered_incompatible_qos_dummy;
    }

    if (callbacks.on_subscription_matched != nullptr) {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_subscription_matched = DomainParticipantListenerImpl::on_subscription_matched;
    } else {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_subscription_matched = DomainParticipantListenerImpl::on_subscription_matched_dummy;
    }

    if (callbacks.on_data_on_readers != nullptr) {
        this->rti_partcipant_listener_->as_subscriberlistener.on_data_on_readers =
            DomainParticipantListenerImpl::on_data_on_readers;
    } else {
        this->rti_partcipant_listener_->as_subscriberlistener.on_data_on_readers =
            DomainParticipantListenerImpl::on_data_on_readers_dummy;
    }

    if (callbacks.on_sample_lost != nullptr) {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener.on_sample_lost =
            DomainParticipantListenerImpl::on_sample_lost;
    } else {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener.on_sample_lost =
            DomainParticipantListenerImpl::on_sample_lost_dummy;
    }

    if (callbacks.on_data_available != nullptr) {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_data_available = DomainParticipantListenerImpl::on_data_available;
    } else {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_data_available = DomainParticipantListenerImpl::on_data_available_dummy;
    }

    if (callbacks.on_sample_rejected != nullptr) {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_sample_rejected = DomainParticipantListenerImpl::on_sample_rejected;
    } else {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_sample_rejected = DomainParticipantListenerImpl::on_sample_rejected_dummy;
    }

    if (callbacks.on_liveliness_changed != nullptr) {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_liveliness_changed = DomainParticipantListenerImpl::on_liveliness_changed;
    } else {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_liveliness_changed = DomainParticipantListenerImpl::on_liveliness_changed_dummy;
    }

    if (callbacks.on_requested_deadline_missed != nullptr) {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_requested_deadline_missed =
            DomainParticipantListenerImpl::on_requested_deadline_missed;
    } else {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_requested_deadline_missed =
            DomainParticipantListenerImpl::on_requested_deadline_missed_dummy;
    }

    if (callbacks.on_requested_incompatible_qos != nullptr) {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_requested_incompatible_qos =
            DomainParticipantListenerImpl::on_requested_incompatible_qos;
    } else {
        this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener
            .on_requested_incompatible_qos =
            DomainParticipantListenerImpl::on_requested_incompatible_qos_dummy;
    }

    this->rti_partcipant_listener_->as_topiclistener.as_listener.listener_data =
        reinterpret_cast<void*>(&this->callbacks_);

    this->rti_partcipant_listener_->as_publisherlistener.as_datawriterlistener.as_listener
        .listener_data = reinterpret_cast<void*>(&this->callbacks_);

    this->rti_partcipant_listener_->as_subscriberlistener.as_datareaderlistener.as_listener
        .listener_data = reinterpret_cast<void*>(&this->callbacks_);
}

DomainParticipantListenerImpl::~DomainParticipantListenerImpl()
{
    if (this->rti_partcipant_listener_) {
        delete this->rti_partcipant_listener_;
        this->rti_partcipant_listener_ = nullptr;
    }
}

DDS_DomainParticipantListener* DomainParticipantListenerImpl::getListener()
{
    return this->rti_partcipant_listener_;
}

void DomainParticipantListenerImpl::on_inconsistent_topic(void* listener_data,
                                                          DDS_Topic* topic,
                                                          const DDS_InconsistentTopicStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_inconsistent_topic == nullptr)
        return;

    hmw_topic_t* hmw_topic = EntityMappingManager::GetInstance()->GetTopic(topic);
    if (!hmw_topic) {
        LOG_ERROR() << "DomainParticipant on_inconsistent_topic - GetTopic failed." << LOG_ENDL;
        return;
    }

    hmw_inconsistent_topic_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromRtiddsToHmw(status,
                                                                                  &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_inconsistent_topic)(hmw_topic, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_offered_deadline_missed(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedDeadlineMissedStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_offered_deadline_missed == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DomainParticipant on_offered_deadline_missed - GetDataWriter failed."
                    << LOG_ENDL;
        return;
    }

    hmw_offered_deadline_missed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromRtiddsToHmw(status,
                                                                                      &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_offered_deadline_missed)(hmw_writer, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_liveliness_lost(void* listener_data,
                                                       DDS_DataWriter* writer,
                                                       const DDS_LivelinessLostStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_liveliness_lost == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DomainParticipant on_liveliness_lost - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_liveliness_lost_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromRtiddsToHmw(status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_liveliness_lost)(hmw_writer, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_offered_incompatible_qos(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedIncompatibleQosStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_offered_incompatible_qos == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DomainParticipant on_offered_incompatible_qos - GetDataWriter failed."
                    << LOG_ENDL;
        return;
    }

    hmw_offered_incompatible_qos_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromRtiddsToHmw(status,
                                                                                       &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_offered_incompatible_qos)(hmw_writer, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_publication_matched(
    void* listener_data, DDS_DataWriter* writer, const DDS_PublicationMatchedStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_publication_matched == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DomainParticipant on_publication_matched - GetDataWriter failed."
                    << LOG_ENDL;
        return;
    }

    hmw_publication_matched_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromRtiddsToHmw(status,
                                                                                   &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_publication_matched)(hmw_writer, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_data_on_readers(void* listener_data, DDS_Subscriber* sub)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_data_on_readers == nullptr)
        return;

    hmw_subscriber_t* hmw_sub = EntityMappingManager::GetInstance()->GetSubscriber(sub);
    if (!hmw_sub) {
        LOG_ERROR() << "DomainParticipant on_data_on_readers - GetSubscriber failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks->data_;
    (callbacks->on_data_on_readers)(hmw_sub, data);
}

void DomainParticipantListenerImpl::on_sample_lost(void* listener_data,
                                                   DDS_DataReader* reader,
                                                   const DDS_SampleLostStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_sample_lost == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_sample_lost - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_sample_lost_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromRtiddsToHmw(status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_sample_lost)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_data_available(void* listener_data, DDS_DataReader* reader)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_data_available == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_data_available - GetDataReader failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks->data_;
    (callbacks->on_data_available)(hmw_reader, data);
}

void DomainParticipantListenerImpl::on_sample_rejected(void* listener_data,
                                                       DDS_DataReader* reader,
                                                       const DDS_SampleRejectedStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_sample_rejected == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_sample_rejected - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_sample_rejected_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromRtiddsToHmw(status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_sample_rejected)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_liveliness_changed(void* listener_data,
                                                          DDS_DataReader* reader,
                                                          const DDS_LivelinessChangedStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_liveliness_changed == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_liveliness_changed - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_liveliness_changed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromRtiddsToHmw(status,
                                                                                  &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_liveliness_changed)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_requested_deadline_missed(
    void* listener_data, DDS_DataReader* reader, const DDS_RequestedDeadlineMissedStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_requested_deadline_missed == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_requested_deadline_missed - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_requested_deadline_missed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromRtiddsToHmw(
        status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_requested_deadline_missed)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_requested_incompatible_qos(
    void* listener_data, DDS_DataReader* reader, const DDS_RequestedIncompatibleQosStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_requested_incompatible_qos == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_requested_incompatible_qos - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_requested_incompatible_qos_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromRtiddsToHmw(
        status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_requested_incompatible_qos)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_subscription_matched(
    void* listener_data, DDS_DataReader* reader, const DDS_SubscriptionMatchedStatus* status)
{
    hmw_domain_participant_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(listener_data);
    if (callbacks->on_subscription_matched == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "DomainParticipant on_subscription_matched - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_subscription_matched_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromRtiddsToHmw(status,
                                                                                    &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_subscription_matched)(hmw_reader, &hmw_status, data);
}

void DomainParticipantListenerImpl::on_publication_matched_dummy(
    void* listener_data, DDS_DataWriter* writer, const DDS_PublicationMatchedStatus* status)
{
}

void DomainParticipantListenerImpl::on_subscription_matched_dummy(
    void* listener_data, DDS_DataReader* reader, const DDS_SubscriptionMatchedStatus* status)
{
}

void DomainParticipantListenerImpl::on_inconsistent_topic_dummy(
    void* listener_data, DDS_Topic* topic, const DDS_InconsistentTopicStatus* status)
{
}

void DomainParticipantListenerImpl::on_liveliness_lost_dummy(void* listener_data,
                                                             DDS_DataWriter* writer,
                                                             const DDS_LivelinessLostStatus* status)
{
}

void DomainParticipantListenerImpl::on_offered_deadline_missed_dummy(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedDeadlineMissedStatus* status)
{
}

void DomainParticipantListenerImpl::on_offered_incompatible_qos_dummy(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedIncompatibleQosStatus* status)
{
}

void DomainParticipantListenerImpl::on_data_on_readers_dummy(void* listener_data,
                                                             DDS_Subscriber* sub)
{
}

void DomainParticipantListenerImpl::on_sample_lost_dummy(void* listener_data,
                                                         DDS_DataReader* reader,
                                                         const DDS_SampleLostStatus* status)
{
}

void DomainParticipantListenerImpl::on_data_available_dummy(void* listener_data,
                                                            DDS_DataReader* reader)
{
}

void DomainParticipantListenerImpl::on_sample_rejected_dummy(void* listener_data,
                                                             DDS_DataReader* reader,
                                                             const DDS_SampleRejectedStatus* status)
{
}

void DomainParticipantListenerImpl::on_liveliness_changed_dummy(
    void* listener_data, DDS_DataReader* reader, const DDS_LivelinessChangedStatus* status)
{
}

void DomainParticipantListenerImpl::on_requested_deadline_missed_dummy(
    void* listener_data, DDS_DataReader* reader, const DDS_RequestedDeadlineMissedStatus* status)
{
}

void DomainParticipantListenerImpl::on_requested_incompatible_qos_dummy(
    void* listener_data, DDS_DataReader* reader, const DDS_RequestedIncompatibleQosStatus* status)
{
}

void DomainParticipantListenerImpl::set_participant_monitor_callback(
    hmw_participant_monitor_callback callback)
{
    this->participant_monitor_callback_ = callback;
    this->participant_monitor_callback_is_set_ = true;
}

void DomainParticipantListenerImpl::set_participant_monitor_callback_data(void* data)
{
    this->participant_monitor_callback_data_ = data;
}

hmw_participant_monitor_callback DomainParticipantListenerImpl::get_participant_monitor_callback()
{
    return this->participant_monitor_callback_;
}

void* DomainParticipantListenerImpl::get_participant_monitor_callback_data()
{
    return this->participant_monitor_callback_data_;
}

bool DomainParticipantListenerImpl::is_participant_monitor_callback_set()
{
    return this->participant_monitor_callback_is_set_;
}
