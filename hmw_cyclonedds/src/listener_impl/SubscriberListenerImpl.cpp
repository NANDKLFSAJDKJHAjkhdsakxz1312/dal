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

#include "hmw_cyclonedds/listener_impl/SubscriberListenerImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_cyclonedds/utils/log.hpp"

static void on_data_on_readers_subscriber(dds_entity_t subscriber, void* arg)
{
    hmw_subscriber_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(arg);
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

static void on_sample_lost_subscriber(dds_entity_t reader, const dds_sample_lost_status_t status, void* arg)
{
    hmw_subscriber_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(arg);
    if (callbacks_->on_sample_lost == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_sample_lost_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr, dds_create_readcondition(reader, DDS_ANY_STATE));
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

static void on_data_available_subscriber(dds_entity_t reader, void* arg)
{
    hmw_subscriber_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(arg);
    if (callbacks_->on_data_available == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr, dds_create_readcondition(reader, DDS_ANY_STATE));
    if (!reader_impl) {
        LOG_ERROR() << "HmwDataReaderImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_reader.handle_ = reader_impl;

    void* data = callbacks_->data_;
    (callbacks_->on_data_available)(&hmw_reader, data);
    delete reader_impl;
}

static void on_sample_rejected_subscriber(dds_entity_t reader, 
    const dds_sample_rejected_status_t status, void* arg)
{
    hmw_subscriber_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(arg);
    if (callbacks_->on_sample_rejected == nullptr)
        return;

    hmw_datareader_t hmw_reader;
    hmw_sample_rejected_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr, dds_create_readcondition(reader, DDS_ANY_STATE));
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

static void on_liveliness_changed_subscriber(dds_entity_t reader, 
    const dds_liveliness_changed_status_t status, void* arg)
{
    hmw_subscriber_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(arg);
    if (callbacks_->on_liveliness_changed == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_liveliness_changed_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr, dds_create_readcondition(reader, DDS_ANY_STATE));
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

static void on_requested_deadline_missed_subscriber(dds_entity_t reader, 
    const dds_requested_deadline_missed_status_t status, void* arg)
{
    hmw_subscriber_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(arg);
    if (callbacks_->on_requested_deadline_missed == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_requested_deadline_missed_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr, dds_create_readcondition(reader, DDS_ANY_STATE));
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

static void on_requested_incompatible_qos_subscriber(
    dds_entity_t reader, const dds_requested_incompatible_qos_status_t status, void* arg)
{
    hmw_subscriber_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(arg);
    if (callbacks_->on_requested_incompatible_qos == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_requested_incompatible_qos_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr, dds_create_readcondition(reader, DDS_ANY_STATE));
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

static void on_subscription_matched_subscriber(dds_entity_t reader, 
    const dds_subscription_matched_status_t  status, void* arg)
{
    hmw_subscriber_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(arg);
    if (callbacks_->on_subscription_matched == nullptr)
        return;
    hmw_datareader_t hmw_reader;
    hmw_subscription_matched_status_t hmw_status;
    HmwDataReaderImpl* reader_impl = new HmwDataReaderImpl(reader, nullptr, dds_create_readcondition(reader, DDS_ANY_STATE));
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

SubscriberListenerImpl::SubscriberListenerImpl(hmw_subscriber_listener_callbacks_t callbacks)
    : callbacks_(callbacks) {}

SubscriberListenerImpl::~SubscriberListenerImpl()
{
    // c_listener release while participant is releasing.
}

dds_listener_t* SubscriberListenerImpl::CycloneDDSListener()
{
    if (c_listener_ == nullptr) {
        c_listener_ = dds_create_listener(NULL);
    }
    dds_lset_data_on_readers_arg(c_listener_, on_data_on_readers_subscriber, &callbacks_, true);
    dds_lset_sample_lost_arg(c_listener_, on_sample_lost_subscriber, &callbacks_, true);
    dds_lset_data_available_arg(c_listener_, on_data_available_subscriber, &callbacks_, true);
    dds_lset_sample_rejected_arg(c_listener_, on_sample_rejected_subscriber, &callbacks_, true);
    dds_lset_liveliness_changed_arg(c_listener_, on_liveliness_changed_subscriber, &callbacks_, true);
    dds_lset_requested_deadline_missed_arg(c_listener_, on_requested_deadline_missed_subscriber, &callbacks_, true);
    dds_lset_requested_incompatible_qos_arg(c_listener_, on_requested_incompatible_qos_subscriber, &callbacks_, true);
    dds_lset_subscription_matched_arg(c_listener_, on_subscription_matched_subscriber, &callbacks_, true);
    return c_listener_;
}