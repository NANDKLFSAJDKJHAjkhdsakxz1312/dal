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

#include "hmw_rticonnextdds/listener_impl/DataWriterListenerImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/utils/EntityMappingManager.hpp"

DataWriterListenerImpl::DataWriterListenerImpl(hmw_datawriter_listener_callbacks_t callbacks)
{
    this->callbacks_ = callbacks;
    this->rti_writer_listener_ = new DDS_DataWriterListener();
    (*this->rti_writer_listener_) = DDS_DataWriterListener_INITIALIZER;

    if (this->callbacks_.on_liveliness_lost != nullptr) {
        this->rti_writer_listener_->on_liveliness_lost = DataWriterListenerImpl::on_liveliness_lost;
    } else {
        this->rti_writer_listener_->on_liveliness_lost =
            DataWriterListenerImpl::on_liveliness_lost_dummy;
    }

    if (this->callbacks_.on_offered_deadline_missed != nullptr) {
        this->rti_writer_listener_->on_offered_deadline_missed =
            DataWriterListenerImpl::on_offered_deadline_missed;
    } else {
        this->rti_writer_listener_->on_offered_deadline_missed =
            DataWriterListenerImpl::on_offered_deadline_missed_dummy;
    }

    if (this->callbacks_.on_offered_incompatible_qos != nullptr) {
        this->rti_writer_listener_->on_offered_incompatible_qos =
            DataWriterListenerImpl::on_offered_incompatible_qos;
    } else {
        this->rti_writer_listener_->on_offered_incompatible_qos =
            DataWriterListenerImpl::on_offered_incompatible_qos_dummy;
    }

    if (this->callbacks_.on_publication_matched != nullptr) {
        this->rti_writer_listener_->on_publication_matched =
            DataWriterListenerImpl::on_publication_matched;
    } else {
        this->rti_writer_listener_->on_publication_matched =
            DataWriterListenerImpl::on_publication_matched_dummy;
    }

    this->rti_writer_listener_->as_listener.listener_data =
        reinterpret_cast<void*>(&this->callbacks_);
}

DataWriterListenerImpl::~DataWriterListenerImpl()
{
    if (this->rti_writer_listener_ != nullptr) {
        delete this->rti_writer_listener_;
        this->rti_writer_listener_ = nullptr;
    }
}

DDS_DataWriterListener* DataWriterListenerImpl::getListener()
{
    return this->rti_writer_listener_;
}

void DataWriterListenerImpl::on_liveliness_lost(void* listener_data,
                                                DDS_DataWriter* writer,
                                                const DDS_LivelinessLostStatus* status)
{
    hmw_datawriter_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_datawriter_listener_callbacks_t*>(listener_data);
    if (callbacks->on_liveliness_lost == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DataWriter on_liveliness_lost - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_liveliness_lost_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromRtiddsToHmw(status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_liveliness_lost)(hmw_writer, &hmw_status, data);
}

void DataWriterListenerImpl::on_offered_deadline_missed(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedDeadlineMissedStatus* status)
{
    hmw_datawriter_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_datawriter_listener_callbacks_t*>(listener_data);
    if (callbacks->on_offered_deadline_missed == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DataWriter on_offered_deadline_missed - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_offered_deadline_missed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromRtiddsToHmw(status,
                                                                                      &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_offered_deadline_missed)(hmw_writer, &hmw_status, data);
}

void DataWriterListenerImpl::on_offered_incompatible_qos(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedIncompatibleQosStatus* status)
{
    hmw_datawriter_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_datawriter_listener_callbacks_t*>(listener_data);
    if (callbacks->on_offered_incompatible_qos == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DataWriter on_offered_incompatible_qos - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_offered_incompatible_qos_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromRtiddsToHmw(status,
                                                                                       &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_offered_incompatible_qos)(hmw_writer, &hmw_status, data);
}

void DataWriterListenerImpl::on_publication_matched(void* listener_data,
                                                    DDS_DataWriter* writer,
                                                    const DDS_PublicationMatchedStatus* status)
{
    hmw_datawriter_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_datawriter_listener_callbacks_t*>(listener_data);
    if (callbacks->on_publication_matched == nullptr)
        return;

    hmw_datawriter_t* hmw_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!hmw_writer) {
        LOG_ERROR() << "DataWriter on_offered_incompatible_qos - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    hmw_publication_matched_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromRtiddsToHmw(status,
                                                                                   &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_publication_matched)(hmw_writer, &hmw_status, data);
}

void DataWriterListenerImpl::on_liveliness_lost_dummy(void* listener_data,
                                                      DDS_DataWriter* writer,
                                                      const DDS_LivelinessLostStatus* status)
{
}

void DataWriterListenerImpl::on_offered_deadline_missed_dummy(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedDeadlineMissedStatus* status)
{
}

void DataWriterListenerImpl::on_offered_incompatible_qos_dummy(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedIncompatibleQosStatus* status)
{
}

void DataWriterListenerImpl::on_publication_matched_dummy(
    void* listener_data, DDS_DataWriter* writer, const DDS_PublicationMatchedStatus* status)
{
}
