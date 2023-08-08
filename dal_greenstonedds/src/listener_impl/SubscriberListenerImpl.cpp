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

#include "dal_greenstonedds/listener_impl/SubscriberListenerImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalSubscriberImpl.hpp"
#include "dal_greenstonedds/entity_impl/DalDataReaderImpl.hpp"
#include "dal_greenstonedds/utils/log.hpp"

using namespace dds::sub;
using namespace dds::core::status;

SubscriberListenerImpl::SubscriberListenerImpl(dal_subscriber_listener_callbacks_t callbacks)
    : callbacks_(callbacks)
{
}

SubscriberListenerImpl::~SubscriberListenerImpl() {}

void SubscriberListenerImpl::on_data_on_readers(dds::sub::Subscriber_ptr subscriber)
{
    if (callbacks_.on_data_on_readers == nullptr)
        return;

    dal_subscriber_t dal_sub;
    DalSubscriberImpl* sub_impl = new DalSubscriberImpl(subscriber, nullptr);
    if (!sub_impl) {
        LOG_ERROR() << "DalSubscriberImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_sub.handle_ = sub_impl;

    void* data = callbacks_.data_;
    (callbacks_.on_data_on_readers)(&dal_sub, data);
    delete sub_impl;
}

void SubscriberListenerImpl::on_sample_lost(DataReader_out reader,
                                            dds::core::status::SampleLostStatus& status)
{
    if (callbacks_.on_sample_lost == nullptr)
        return;

    dal_datareader_t dal_reader;
    dal_sample_lost_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromGsddsToDal(&status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_lost)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_data_available(DataReader_out reader)
{
    if (callbacks_.on_data_available == nullptr)
        return;

    dal_datareader_t dal_reader;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;

    void* data = callbacks_.data_;
    (callbacks_.on_data_available)(&dal_reader, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_sample_rejected(DataReader_out reader,
                                                dds::core::status::SampleRejectedStatus& status)
{
    if (callbacks_.on_sample_rejected == nullptr)
        return;

    dal_datareader_t dal_reader;
    dal_sample_rejected_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromGsddsToDal(&status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_rejected)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_liveliness_changed(
    DataReader_out reader, dds::core::status::LivelinessChangedStatus& status)
{
    if (callbacks_.on_liveliness_changed == nullptr)
        return;
    dal_datareader_t dal_reader;
    dal_liveliness_changed_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromGsddsToDal(&status,
                                                                                 &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_changed)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_requested_deadline_missed(
    DataReader_out reader, dds::core::status::RequestedDeadlineMissedStatus& status)
{
    if (callbacks_.on_requested_deadline_missed == nullptr)
        return;
    dal_datareader_t dal_reader;
    dal_requested_deadline_missed_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromGsddsToDal(&status,
                                                                                       &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_deadline_missed)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_requested_incompatible_qos(
    DataReader_out reader, dds::core::status::RequestedIncompatibleQosStatus& status)
{
    if (callbacks_.on_requested_incompatible_qos == nullptr)
        return;
    dal_datareader_t dal_reader;
    dal_requested_incompatible_qos_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromGsddsToDal(
        &status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_incompatible_qos)(&dal_reader, &dal_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_subscription_matched(
    DataReader_out reader, dds::core::status::SubscriptionMatchedStatus& status)
{
    if (callbacks_.on_subscription_matched == nullptr)
        return;
    dal_datareader_t dal_reader;
    dal_subscription_matched_status_t dal_status;
    DalDataReaderImpl* reader_impl = new DalDataReaderImpl(reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "DalDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromGsddsToDal(&status,
                                                                                   &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_subscription_matched)(&dal_reader, &dal_status, data);
    delete reader_impl;
}