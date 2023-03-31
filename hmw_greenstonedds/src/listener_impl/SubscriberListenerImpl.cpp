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

#include "hmw_greenstonedds/listener_impl/SubscriberListenerImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_greenstonedds/utils/log.hpp"

using namespace dds::sub;
using namespace dds::core::status;

SubscriberListenerImpl::SubscriberListenerImpl(hmw_subscriber_listener_callbacks_t callbacks)
    : callbacks_(callbacks)
{
}

SubscriberListenerImpl::~SubscriberListenerImpl() {}

void SubscriberListenerImpl::on_data_on_readers(dds::sub::Subscriber_ptr subscriber)
{
    if (callbacks_.on_data_on_readers == nullptr)
        return;

    hmw_subscriber_t hmw_sub;
    HmwSubscriberImpl* sub_impl = new HmwSubscriberImpl(subscriber, nullptr);
    if (!sub_impl) {
        LOG_ERROR() << "HmwSubscriberImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_sub.handle_ = sub_impl;

    void* data = callbacks_.data_;
    (callbacks_.on_data_on_readers)(&hmw_sub, data);
    delete sub_impl;
}

void SubscriberListenerImpl::on_sample_lost(DataReader_out reader,
                                            dds::core::status::SampleLostStatus& status)
{
    if (callbacks_.on_sample_lost == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_sample_lost_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromGsddsToHmw(&status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_lost)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_data_available(DataReader_out reader)
{
    if (callbacks_.on_data_available == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;

    void* data = callbacks_.data_;
    (callbacks_.on_data_available)(&hmw_reader, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_sample_rejected(DataReader_out reader,
                                                dds::core::status::SampleRejectedStatus& status)
{
    if (callbacks_.on_sample_rejected == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_sample_rejected_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromGsddsToHmw(&status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_rejected)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_liveliness_changed(
    DataReader_out reader, dds::core::status::LivelinessChangedStatus& status)
{
    if (callbacks_.on_liveliness_changed == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_liveliness_changed_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromGsddsToHmw(&status,
                                                                                 &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_changed)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_requested_deadline_missed(
    DataReader_out reader, dds::core::status::RequestedDeadlineMissedStatus& status)
{
    if (callbacks_.on_requested_deadline_missed == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_requested_deadline_missed_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromGsddsToHmw(&status,
                                                                                       &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_deadline_missed)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_requested_incompatible_qos(
    DataReader_out reader, dds::core::status::RequestedIncompatibleQosStatus& status)
{
    if (callbacks_.on_requested_incompatible_qos == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_requested_incompatible_qos_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromGsddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_incompatible_qos)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_subscription_matched(
    DataReader_out reader, dds::core::status::SubscriptionMatchedStatus& status)
{
    if (callbacks_.on_subscription_matched == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_subscription_matched_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromGsddsToHmw(&status,
                                                                                   &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_subscription_matched)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}