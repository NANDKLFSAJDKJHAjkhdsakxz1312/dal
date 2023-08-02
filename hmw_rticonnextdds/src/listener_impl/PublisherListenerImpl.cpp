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

#include "hmw_rticonnextdds/listener_impl/PublisherListenerImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/utils/EntityMappingManager.hpp"

PublisherListenerImpl::PublisherListenerImpl(hmw_publisher_listener_callbacks_t callbacks)
{
    this->callbacks_ = callbacks;
    this->rti_pub_listener_ = new DDS_PublisherListener();
    *(this->rti_pub_listener_) = DDS_PublisherListener_INITIALIZER;

    if (this->callbacks_.on_offered_deadline_missed) {
        this->rti_pub_listener_->as_datawriterlistener.on_offered_deadline_missed =
            PublisherListenerImpl::on_offered_deadline_missed;
    } else {
        this->rti_pub_listener_->as_datawriterlistener.on_offered_deadline_missed =
            PublisherListenerImpl::on_offered_deadline_missed_dummy;
    }

    if (this->callbacks_.on_liveliness_lost) {
        this->rti_pub_listener_->as_datawriterlistener.on_liveliness_lost =
            PublisherListenerImpl::on_liveliness_lost;
    } else {
        this->rti_pub_listener_->as_datawriterlistener.on_liveliness_lost =
            PublisherListenerImpl::on_liveliness_lost_dummy;
    }

    if (this->callbacks_.on_offered_incompatible_qos) {
        this->rti_pub_listener_->as_datawriterlistener.on_offered_incompatible_qos =
            PublisherListenerImpl::on_offered_incompatible_qos;
    } else {
        this->rti_pub_listener_->as_datawriterlistener.on_offered_incompatible_qos =
            PublisherListenerImpl::on_offered_incompatible_qos_dummy;
    }

    if (this->callbacks_.on_publication_matched) {
        this->rti_pub_listener_->as_datawriterlistener.on_publication_matched =
            PublisherListenerImpl::on_publication_matched;
    } else {
        this->rti_pub_listener_->as_datawriterlistener.on_publication_matched =
            PublisherListenerImpl::on_publication_matched_dummy;
    }

    this->rti_pub_listener_->as_datawriterlistener.as_listener.listener_data =
        reinterpret_cast<void*>(&this->callbacks_);
}

PublisherListenerImpl::~PublisherListenerImpl()
{
    if (this->rti_pub_listener_) {
        delete this->rti_pub_listener_;
        this->rti_pub_listener_ = nullptr;
    }
}

DDS_PublisherListener* PublisherListenerImpl::getListener()
{
    return this->rti_pub_listener_;
}

void PublisherListenerImpl::on_offered_deadline_missed(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedDeadlineMissedStatus* status)
{
    hmw_publisher_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_publisher_listener_callbacks_t*>(listener_data);
    if (callbacks->on_offered_deadline_missed == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "Publisher on_offered_deadline_missed - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_offered_deadline_missed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromRtiddsToHmw(status,
                                                                                      &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_offered_deadline_missed)(hmw_writer, &hmw_status, data);
}

void PublisherListenerImpl::on_liveliness_lost(void* listener_data,
                                               DDS_DataWriter* writer,
                                               const DDS_LivelinessLostStatus* status)
{
    hmw_publisher_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_publisher_listener_callbacks_t*>(listener_data);
    if (callbacks->on_liveliness_lost == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "Publisher on_liveliness_lost - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_liveliness_lost_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromRtiddsToHmw(status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_liveliness_lost)(hmw_writer, &hmw_status, data);
}

void PublisherListenerImpl::on_offered_incompatible_qos(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedIncompatibleQosStatus* status)
{
    hmw_publisher_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_publisher_listener_callbacks_t*>(listener_data);
    if (callbacks->on_offered_incompatible_qos == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "Publisher on_offered_incompatible_qos - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_offered_incompatible_qos_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromRtiddsToHmw(status,
                                                                                       &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_offered_incompatible_qos)(hmw_writer, &hmw_status, data);
}

void PublisherListenerImpl::on_publication_matched(void* listener_data,
                                                   DDS_DataWriter* writer,
                                                   const DDS_PublicationMatchedStatus* status)
{
    hmw_publisher_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_publisher_listener_callbacks_t*>(listener_data);
    if (callbacks->on_publication_matched == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "Publisher on_liveliness_lost - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_publication_matched_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromRtiddsToHmw(status,
                                                                                   &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_publication_matched)(hmw_writer, &hmw_status, data);
}

void PublisherListenerImpl::on_offered_deadline_missed_dummy(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedDeadlineMissedStatus* status)
{
}

void PublisherListenerImpl::on_liveliness_lost_dummy(void* listener_data,
                                                     DDS_DataWriter* writer,
                                                     const DDS_LivelinessLostStatus* status)
{
}

void PublisherListenerImpl::on_offered_incompatible_qos_dummy(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedIncompatibleQosStatus* status)
{
}

void PublisherListenerImpl::on_publication_matched_dummy(void* listener_data,
                                                         DDS_DataWriter* writer,
                                                         const DDS_PublicationMatchedStatus* status)
{
}