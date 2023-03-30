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

#include "hmw_greenstonedds/listener_impl/PublisherListenerImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_greenstonedds/utils/log.hpp"

using namespace dds::pub;

PublisherListenerImpl::PublisherListenerImpl(
    hmw_publisher_listener_callbacks_t callbacks)
    : callbacks_(callbacks)
{
}

PublisherListenerImpl::~PublisherListenerImpl() {}

void PublisherListenerImpl::on_offered_deadline_missed(
        DataWriter_out dataWriter,
        const dds::core::status::OfferedDeadlineMissedStatus& status)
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

void PublisherListenerImpl::on_offered_incompatible_qos(
        DataWriter_out writer,
        const dds::core::status::OfferedIncompatibleQosStatus&  status)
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

void PublisherListenerImpl::on_liveliness_lost(
            DataWriter_out dataWriter, 
            dds::core::status::LivelinessLostStatus &status)
{
    // if (callbacks_.on_liveliness_lost == nullptr)
    //     return;

    // hmw_datawriter_t hmw_writer;
    // hmw_liveliness_lost_status_t hmw_status;
    // HmwDataWriterImpl* writer_impl = new HmwDataWriterImpl(dataWriter, nullptr);
    // if (!writer_impl) {
    //     LOG_ERROR() << "HmwDataWriterImpl memory allocation failed."
    //                 << LOG_ENDL;
    //     return;
    // }
    // hmw_writer.handle_ = writer_impl;
    // StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromGsddsToHmw(
    //     &status, &hmw_status);

    // void* data = callbacks_.data_;
    // (callbacks_.on_liveliness_lost)(&hmw_writer, &hmw_status, data);
    // delete writer_impl;
}

void PublisherListenerImpl::on_publication_matched(
            DataWriter_out writer,
            const dds::core::status::PublicationMatchedStatus& status)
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
