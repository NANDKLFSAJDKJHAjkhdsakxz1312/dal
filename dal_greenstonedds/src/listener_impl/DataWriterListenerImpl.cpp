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

#include "dal_greenstonedds/listener_impl/DataWriterListenerImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_greenstonedds/utils/log.hpp"

using namespace dds::pub;
using namespace dds::core::status;

DataWriterListenerImpl::DataWriterListenerImpl(dal_datawriter_listener_callbacks_t callbacks)
    : callbacks_(callbacks)
{
}

DataWriterListenerImpl::~DataWriterListenerImpl() {}

void DataWriterListenerImpl::on_liveliness_lost(DataWriter_out dataWriter,
                                                dds::core::status::LivelinessLostStatus& status)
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

void DataWriterListenerImpl::on_offered_deadline_missed(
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

void DataWriterListenerImpl::on_offered_incompatible_qos(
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

void DataWriterListenerImpl::on_publication_matched(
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
