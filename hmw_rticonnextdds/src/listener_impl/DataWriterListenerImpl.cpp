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

DataWriterListenerImpl::DataWriterListenerImpl(hmw_datawriter_listener_callbacks_t callbacks)
    : callbacks_(callbacks) {}

DataWriterListenerImpl::~DataWriterListenerImpl()
{
}

void DataWriterListenerImpl::on_liveliness_lost(DDSDataWriter* writer, 
    const DDS_LivelinessLostStatus &status)
{
    if (this->callbacks_.on_liveliness_lost == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_liveliness_lost_status_t hmw_status;
    Rti_T_DataWriter *t_writer = (Rti_T_DataWriter*)(writer);
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(t_writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromRtiddsToHmw(&status,
                                                                                &hmw_status);

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_liveliness_lost)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

void DataWriterListenerImpl::on_offered_deadline_missed(DDSDataWriter* writer, 
    const DDS_OfferedDeadlineMissedStatus &status)
{
    if (this->callbacks_.on_offered_deadline_missed == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_offered_deadline_missed_status_t hmw_status;
    Rti_T_DataWriter *t_writer = (Rti_T_DataWriter*)(writer);
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(t_writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromRtiddsToHmw(&status,
                                                                                       &hmw_status);

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_offered_deadline_missed)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

void DataWriterListenerImpl::on_offered_incompatible_qos(DDSDataWriter* writer, 
    const DDS_OfferedIncompatibleQosStatus &status)
{
    if (this->callbacks_.on_offered_incompatible_qos == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_offered_incompatible_qos_status_t hmw_status;
    Rti_T_DataWriter *t_writer = (Rti_T_DataWriter*)(writer);
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(t_writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromRtiddsToHmw(
        &status, &hmw_status);

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_offered_incompatible_qos)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}

void DataWriterListenerImpl::on_publication_matched(DDSDataWriter* writer, 
    const DDS_PublicationMatchedStatus  &status)
{
    if (this->callbacks_.on_publication_matched == nullptr)
        return;

    hmw_datawriter_t hmw_writer;
    hmw_publication_matched_status_t hmw_status;
    Rti_T_DataWriter *t_writer = (Rti_T_DataWriter*)(writer);
    HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(t_writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "HmwDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromRtiddsToHmw(&status,
                                                                                    &hmw_status);

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_publication_matched)(&hmw_writer, &hmw_status, data);
    delete writer_impl;
}
