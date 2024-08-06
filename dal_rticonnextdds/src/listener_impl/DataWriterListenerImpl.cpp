/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "dal_rticonnextdds/listener_impl/DataWriterListenerImpl.hpp"
#include "dal_rticonnextdds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_rticonnextdds/utils/log.hpp"
#include "dal_rticonnextdds/utils/EntityMappingManager.hpp"

DataWriterListenerImpl::DataWriterListenerImpl(dal_datawriter_listener_callbacks_t callbacks)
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
    dal_datawriter_listener_callbacks_t* callbacks =
        reinterpret_cast<dal_datawriter_listener_callbacks_t*>(listener_data);
    if (callbacks->on_liveliness_lost == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingGetDataWriter(writer);
    if (dal_writer == nullptr) {
        return;
    }

    dal_liveliness_lost_status_t dal_status;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromRtiddsToDal(status, &dal_status);

    void* data = callbacks->data_;
    (callbacks->on_liveliness_lost)(dal_writer, &dal_status, data);
}

void DataWriterListenerImpl::on_offered_deadline_missed(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedDeadlineMissedStatus* status)
{
    dal_datawriter_listener_callbacks_t* callbacks =
        reinterpret_cast<dal_datawriter_listener_callbacks_t*>(listener_data);
    if (callbacks->on_offered_deadline_missed == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingGetDataWriter(writer);
    if (dal_writer == nullptr) {
        return;
    }

    dal_offered_deadline_missed_status_t dal_status;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromRtiddsToDal(status,
                                                                                      &dal_status);

    void* data = callbacks->data_;
    (callbacks->on_offered_deadline_missed)(dal_writer, &dal_status, data);
}

void DataWriterListenerImpl::on_offered_incompatible_qos(
    void* listener_data, DDS_DataWriter* writer, const DDS_OfferedIncompatibleQosStatus* status)
{
    dal_datawriter_listener_callbacks_t* callbacks =
        reinterpret_cast<dal_datawriter_listener_callbacks_t*>(listener_data);
    if (callbacks->on_offered_incompatible_qos == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingGetDataWriter(writer);
    if (dal_writer == nullptr) {
        return;
    }

    dal_offered_incompatible_qos_status_t dal_status;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromRtiddsToDal(status,
                                                                                       &dal_status);

    void* data = callbacks->data_;
    (callbacks->on_offered_incompatible_qos)(dal_writer, &dal_status, data);
}

void DataWriterListenerImpl::on_publication_matched(void* listener_data,
                                                    DDS_DataWriter* writer,
                                                    const DDS_PublicationMatchedStatus* status)
{
    dal_datawriter_listener_callbacks_t* callbacks =
        reinterpret_cast<dal_datawriter_listener_callbacks_t*>(listener_data);
    if (callbacks->on_publication_matched == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingGetDataWriter(writer);
    if (dal_writer == nullptr) {
        return;
    }

    dal_publication_matched_status_t dal_status;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromRtiddsToDal(status,
                                                                                   &dal_status);

    void* data = callbacks->data_;
    (callbacks->on_publication_matched)(dal_writer, &dal_status, data);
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
