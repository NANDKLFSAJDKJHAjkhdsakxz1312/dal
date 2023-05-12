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

#include "hmw_cyclonedds/listener_impl/DomainParticipantListenerImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_cyclonedds/utils/log.hpp"

static void on_inconsistent_topic_participant(dds_entity_t topic, 
    const dds_inconsistent_topic_status_t status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_inconsistent_topic == nullptr)
        return;

    hmw_topic_t hmw_topic;
    hmw_inconsistent_topic_status_t hmw_status;
    HmwTopicImpl* topic_impl = new HmwTopicImpl(topic, nullptr);
    if (!topic_impl) {
        LOG_ERROR() << "HmwTopicImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_topic.handle_ = topic_impl;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromCycloneddsToHmw(&status,
                                                                                   &hmw_status);

    void* data = callbacks_->data_;
    (callbacks_->on_inconsistent_topic)(&hmw_topic, &hmw_status, data);
    delete topic_impl;
}

static void on_liveliness_lost_participant(dds_entity_t writer, 
    const dds_liveliness_lost_status_t status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_liveliness_lost == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_liveliness_lost_status_t hmw_status;
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromCycloneddsToHmw(&status,
                                                                                &hmw_status);

    void* data = callbacks_->data_;
    (callbacks_->on_liveliness_lost)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

static void on_offered_deadline_missed_participant(dds_entity_t writer, 
    const dds_offered_deadline_missed_status_t status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_offered_deadline_missed == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_offered_deadline_missed_status_t hmw_status;
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromCycloneddsToHmw(&status,
                                                                                       &hmw_status);

    void* data = callbacks_->data_;
    (callbacks_->on_offered_deadline_missed)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

static void on_offered_incompatible_qos_participant(dds_entity_t writer, 
    const dds_offered_incompatible_qos_status_t status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_offered_incompatible_qos == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_offered_incompatible_qos_status_t hmw_status;
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromCycloneddsToHmw(
        &status, &hmw_status);
    void* data = callbacks_->data_;
    (callbacks_->on_offered_incompatible_qos)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

static void on_data_on_readers_participant(dds_entity_t subscriber, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_data_on_readers == nullptr)
        return;

    hmw_subscriber_t hmw_sub;
    HmwSubscriberImpl* sub_impl = new HmwSubscriberImpl(subscriber, nullptr);
    if (!sub_impl) {
        LOG_ERROR() << "HmwSubscriberImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_sub.handle_ = sub_impl;
    void* data = callbacks_->data_;
    (callbacks_->on_data_on_readers)(&hmw_sub, data);
    delete sub_impl;
}

static void on_sample_lost_participant(dds_entity_t reader, 
    const dds_sample_lost_status_t status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_sample_lost == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_sample_lost_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromCycloneddsToHmw(&status, &hmw_status);

    void* data = callbacks_->data_;
    (callbacks_->on_sample_lost)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

static void on_data_available_participant(dds_entity_t reader, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_data_available == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;

    void* data = callbacks_->data_;
    (callbacks_->on_data_available)(&hmw_reader, data);
    delete reader_impl;
}

static void on_sample_rejected_participant(dds_entity_t reader, 
    const dds_sample_rejected_status_t status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_sample_rejected == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_sample_rejected_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromCycloneddsToHmw(&status,
                                                                                &hmw_status);

    void* data = callbacks_->data_;
    (callbacks_->on_sample_rejected)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

static void on_liveliness_changed_participant(dds_entity_t reader, 
    const dds_liveliness_changed_status_t status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_liveliness_changed == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_liveliness_changed_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromCycloneddsToHmw(&status,
                                                                                   &hmw_status);

    void* data = callbacks_->data_;
    (callbacks_->on_liveliness_changed)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

static void on_requested_deadline_missed_participant(dds_entity_t reader, 
    const dds_requested_deadline_missed_status_t status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_requested_deadline_missed == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_requested_deadline_missed_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromCycloneddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_->data_;
    (callbacks_->on_requested_deadline_missed)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

static void on_requested_incompatible_qos_participant(dds_entity_t reader, 
    const dds_requested_incompatible_qos_status_t status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_requested_incompatible_qos == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_requested_incompatible_qos_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromCycloneddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_->data_;
    (callbacks_->on_requested_incompatible_qos)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

static void on_publication_matched_participant(dds_entity_t writer, 
    const dds_publication_matched_status_t status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_publication_matched == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_publication_matched_status_t hmw_status;
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromCycloneddsToHmw(&status,
                                                                                    &hmw_status);

    void* data = callbacks_->data_;
    (callbacks_->on_publication_matched)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

static void on_subscription_matched_participant(dds_entity_t reader, 
    const dds_subscription_matched_status_t  status, void* arg)
{
    hmw_domain_participant_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_domain_participant_listener_callbacks_t*>(arg);
    if (callbacks_->on_subscription_matched == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_subscription_matched_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromCycloneddsToHmw(&status,
                                                                                     &hmw_status);

    void* data = callbacks_->data_;
    (callbacks_->on_subscription_matched)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

static void on_participant_discovery(dds_entity_t participant, void* info)
{   
    // dds_entity_t waitset = dds_create_waitset(DDS_CYCLONEDDS_HANDLE);
    // if (waitset < 0) {
    //     LOG_ERROR() << "HmwDataReaderImpl failed to create waitset." << LOG_ENDL;
    //     return;
    // }

    // sd_participant_ = dds_create_reader(this->ppant, DDS_BUILTIN_TOPIC_DCPSPARTICIPANT, nullptr, nullptr);
    // if (sd_participant_) {
    //     LOG_ERROR() << "HmwDataReaderImpl create cyclone DCPSParticipant reader failed." << LOG_ENDL;
    //     return;
    // }
    
    // if (dds_set_status_mask(sd_participant_, DDS_DATA_AVAILABLE_STATUS) < 0) {
    //     LOG_ERROR() << "HmwDataReaderImpl set status mask of cyclone DCPSParticipant reader failed." << LOG_ENDL;
    //     return;
    // }

    // if (dds_waitset_attach(waitset, sd_participant_, 0) < 0) {
    //     LOG_ERROR() << "HmwDataReaderImpl failed to attach entities to waitset." << LOG_ENDL;
    //     delete(waitset);
    //     return;
    // }
}


DomainParticipantListenerImpl::DomainParticipantListenerImpl(
    hmw_domain_participant_listener_callbacks_t callbacks)
{
    callbacks_ = callbacks;
    participant_monitor_callback_ = nullptr;
}

DomainParticipantListenerImpl::~DomainParticipantListenerImpl()
{
    // c_listener release while releasing participant.
}

void DomainParticipantListenerImpl::set_participant_monitor_callback(
    hmw_participant_monitor_callback callback)
{
<<<<<<< HEAD
    participant_monitor_callback_ = callback;
=======
    this->participant_monitor_callback_ = callback;
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
}

void DomainParticipantListenerImpl::set_participant_monitor_callback_data(void* data)
{
<<<<<<< HEAD
    participant_monitor_callback_data_ = data;
=======
    this->participant_monitor_callback_data_ = data;
}

hmw_participant_monitor_callback DomainParticipantListenerImpl::get_participant_monitor_callback()
{
    return this->participant_monitor_callback_;
}

void* DomainParticipantListenerImpl::get_participant_monitor_callback_data()
{
    return this->participant_monitor_callback_data_;
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
}

dds_listener_t* DomainParticipantListenerImpl::CycloneDDSListener()
{
    if (c_listener_ == nullptr) {
        c_listener_ = dds_create_listener(NULL);
    }
    dds_lset_inconsistent_topic_arg(c_listener_, on_inconsistent_topic_participant, &callbacks_, true);
    dds_lset_liveliness_lost_arg(c_listener_, on_liveliness_lost_participant, &callbacks_, true);
    dds_lset_offered_deadline_missed_arg(c_listener_, on_offered_deadline_missed_participant, &callbacks_, true);
    dds_lset_offered_incompatible_qos_arg(c_listener_, on_offered_incompatible_qos_participant, &callbacks_, true);
    dds_lset_data_on_readers_arg(c_listener_, on_data_on_readers_participant, &callbacks_, true);
    
    dds_lset_sample_lost_arg(c_listener_, on_sample_lost_participant, &callbacks_, true);
    dds_lset_data_available_arg(c_listener_, on_data_available_participant, &callbacks_, true);
    dds_lset_sample_rejected_arg(c_listener_, on_sample_rejected_participant, &callbacks_, true);
    dds_lset_liveliness_changed_arg(c_listener_, on_liveliness_changed_participant, &callbacks_, true);
    dds_lset_requested_deadline_missed_arg(c_listener_, on_requested_deadline_missed_participant, &callbacks_, true);
    dds_lset_requested_incompatible_qos_arg(c_listener_, on_requested_incompatible_qos_participant, &callbacks_, true);
    dds_lset_publication_matched_arg(c_listener_, on_publication_matched_participant, &callbacks_, true);
    dds_lset_subscription_matched_arg(c_listener_, on_subscription_matched_participant, &callbacks_, true);

    return c_listener_;
}
