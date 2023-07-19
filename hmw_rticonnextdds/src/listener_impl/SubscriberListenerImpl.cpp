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

#include "hmw_rticonnextdds/listener_impl/SubscriberListenerImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_rticonnextdds/utils/log.hpp"

SubscriberListenerImpl::SubscriberListenerImpl(hmw_subscriber_listener_callbacks_t callbacks)
    : callbacks_(callbacks) 
{
}

SubscriberListenerImpl::~SubscriberListenerImpl()
{
}

void SubscriberListenerImpl::on_data_on_readers(DDSSubscriber* sub)
{
    if (this->callbacks_.on_data_on_readers == nullptr)
        return;

    hmw_subscriber_t hmw_sub;
    HmwSubscriberImpl* sub_impl = new HmwSubscriberImpl(sub, nullptr);
    if (!sub_impl) {
        LOG_ERROR() << "HmwSubscriberImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_sub.handle_ = sub_impl;

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_data_on_readers)(&hmw_sub, data);
    delete sub_impl;
}

void SubscriberListenerImpl::on_sample_lost(DDSDataReader* reader, const DDS_SampleLostStatus& status)
{
    if (this->callbacks_.on_sample_lost == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_sample_lost_status_t hmw_status;
    Rti_T_DataReader *t_reader = (Rti_T_DataReader*)t_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(t_reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromRtiddsToHmw(&status, &hmw_status);

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_sample_lost)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_data_available(DDSDataReader* reader)
{
    if (this->callbacks_.on_data_available == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    Rti_T_DataReader *t_reader = (Rti_T_DataReader*)t_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(t_reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_data_available)(&hmw_reader, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_sample_rejected(DDSDataReader* reader, 
    const DDS_SampleRejectedStatus& status)
{
    if (this->callbacks_.on_sample_rejected == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_sample_rejected_status_t hmw_status;
    Rti_T_DataReader *t_reader = (Rti_T_DataReader*)t_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(t_reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromRtiddsToHmw(&status,
                                                                                &hmw_status);

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_sample_rejected)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_liveliness_changed(DDSDataReader* reader, 
    const DDS_LivelinessChangedStatus& status)
{
    if (this->callbacks_.on_liveliness_changed == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_liveliness_changed_status_t hmw_status;
    Rti_T_DataReader *t_reader = (Rti_T_DataReader*)t_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(t_reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromRtiddsToHmw(&status,
                                                                                   &hmw_status);

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_liveliness_changed)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_requested_deadline_missed(DDSDataReader* reader, 
    const DDS_RequestedDeadlineMissedStatus& status)
{
    if (this->callbacks_.on_requested_deadline_missed == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_requested_deadline_missed_status_t hmw_status;
    Rti_T_DataReader *t_reader = (Rti_T_DataReader*)t_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(t_reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromRtiddsToHmw(
        &status, &hmw_status);

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_requested_deadline_missed)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_requested_incompatible_qos(
    DDSDataReader* reader, const DDS_RequestedIncompatibleQosStatus& status)
{
    if (this->callbacks_.on_requested_incompatible_qos == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_requested_incompatible_qos_status_t hmw_status;
    Rti_T_DataReader *t_reader = (Rti_T_DataReader*)t_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(t_reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromRtiddsToHmw(
        &status, &hmw_status);

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_requested_incompatible_qos)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}

void SubscriberListenerImpl::on_subscription_matched(DDSDataReader* reader, 
    const DDS_SubscriptionMatchedStatus& status)
{
    if (this->callbacks_.on_subscription_matched == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_subscription_matched_status_t hmw_status;
    Rti_T_DataReader *t_reader = (Rti_T_DataReader*)t_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(t_reader, nullptr);
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromRtiddsToHmw(&status,
                                                                                     &hmw_status);

    void* data = this->callbacks_.data_;
    (this->callbacks_.on_subscription_matched)(&hmw_reader, &hmw_status, data);
    delete reader_impl;
}
