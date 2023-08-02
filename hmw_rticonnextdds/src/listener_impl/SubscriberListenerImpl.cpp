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
#include "hmw_rticonnextdds/utils/EntityMappingManager.hpp"

SubscriberListenerImpl::SubscriberListenerImpl(hmw_subscriber_listener_callbacks_t callbacks)
{
    this->callbacks_ = callbacks;
    this->rti_sub_listener_ = new DDS_SubscriberListener();
    *(this->rti_sub_listener_) = DDS_SubscriberListener_INITIALIZER;

    if (this->callbacks_.on_data_on_readers) {
        this->rti_sub_listener_->on_data_on_readers = SubscriberListenerImpl::on_data_on_readers;
    } else {
        this->rti_sub_listener_->on_data_on_readers =
            SubscriberListenerImpl::on_data_on_readers_dummy;
    }

    if (this->callbacks_.on_sample_lost) {
        this->rti_sub_listener_->as_datareaderlistener.on_sample_lost =
            SubscriberListenerImpl::on_sample_lost;
    } else {
        this->rti_sub_listener_->as_datareaderlistener.on_sample_lost =
            SubscriberListenerImpl::on_sample_lost_dummy;
    }

    if (this->callbacks_.on_requested_deadline_missed) {
        this->rti_sub_listener_->as_datareaderlistener.on_requested_deadline_missed =
            SubscriberListenerImpl::on_requested_deadline_missed;
    } else {
        this->rti_sub_listener_->as_datareaderlistener.on_requested_deadline_missed =
            SubscriberListenerImpl::on_requested_deadline_missed_dummy;
    }

    if (this->callbacks_.on_requested_incompatible_qos) {
        this->rti_sub_listener_->as_datareaderlistener.on_requested_incompatible_qos =
            SubscriberListenerImpl::on_requested_incompatible_qos;
    } else {
        this->rti_sub_listener_->as_datareaderlistener.on_requested_incompatible_qos =
            SubscriberListenerImpl::on_requested_incompatible_qos_dummy;
    }

    if (this->callbacks_.on_sample_rejected) {
        this->rti_sub_listener_->as_datareaderlistener.on_sample_rejected =
            SubscriberListenerImpl::on_sample_rejected;
    } else {
        this->rti_sub_listener_->as_datareaderlistener.on_sample_rejected =
            SubscriberListenerImpl::on_sample_rejected_dummy;
    }

    if (this->callbacks_.on_liveliness_changed) {
        this->rti_sub_listener_->as_datareaderlistener.on_liveliness_changed =
            SubscriberListenerImpl::on_liveliness_changed;
    } else {
        this->rti_sub_listener_->as_datareaderlistener.on_liveliness_changed =
            SubscriberListenerImpl::on_liveliness_changed_dummy;
    }

    if (this->callbacks_.on_data_available) {
        this->rti_sub_listener_->as_datareaderlistener.on_data_available =
            SubscriberListenerImpl::on_data_available;
    } else {
        this->rti_sub_listener_->as_datareaderlistener.on_data_available =
            SubscriberListenerImpl::on_data_available_dummy;
    }

    if (this->callbacks_.on_subscription_matched) {
        this->rti_sub_listener_->as_datareaderlistener.on_subscription_matched =
            SubscriberListenerImpl::on_subscription_matched;
    } else {
        this->rti_sub_listener_->as_datareaderlistener.on_subscription_matched =
            SubscriberListenerImpl::on_subscription_matched_dummy;
    }

    this->rti_sub_listener_->as_datareaderlistener.as_listener.listener_data =
        reinterpret_cast<void*>(&this->callbacks_);
}
SubscriberListenerImpl::~SubscriberListenerImpl()
{
    if (this->rti_sub_listener_) {
        delete this->rti_sub_listener_;
        this->rti_sub_listener_ = nullptr;
    }
}

DDS_SubscriberListener* SubscriberListenerImpl::getListener()
{
    return this->rti_sub_listener_;
}

void SubscriberListenerImpl::on_data_on_readers(void* listener_data, DDS_Subscriber* sub)
{
    hmw_subscriber_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(listener_data);
    if (callbacks->on_data_on_readers == nullptr)
        return;

    hmw_subscriber_t* hmw_sub = EntityMappingManager::GetInstance()->GetSubscriber(sub);
    if (!hmw_sub) {
        LOG_ERROR() << "Subscriber on_data_on_readers - GetSubscriber failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks->data_;
    (callbacks->on_data_on_readers)(hmw_sub, data);
}

void SubscriberListenerImpl::on_sample_lost(void* listener_data,
                                            DDS_DataReader* reader,
                                            const DDS_SampleLostStatus* status)
{
    hmw_subscriber_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(listener_data);
    if (callbacks->on_sample_lost == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_sample_lost - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_sample_lost_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromRtiddsToHmw(status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_sample_lost)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_data_available(void* listener_data, DDS_DataReader* reader)
{
    hmw_subscriber_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(listener_data);
    if (callbacks->on_data_available == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_data_available - GetDataReader failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks->data_;
    (callbacks->on_data_available)(hmw_reader, data);
}

void SubscriberListenerImpl::on_sample_rejected(void* listener_data,
                                                DDS_DataReader* reader,
                                                const DDS_SampleRejectedStatus* status)
{
    hmw_subscriber_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(listener_data);
    if (callbacks->on_sample_rejected == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_sample_rejected - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_sample_rejected_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromRtiddsToHmw(status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_sample_rejected)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_liveliness_changed(void* listener_data,
                                                   DDS_DataReader* reader,
                                                   const DDS_LivelinessChangedStatus* status)
{
    hmw_subscriber_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(listener_data);
    if (callbacks->on_liveliness_changed == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_liveliness_changed - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_liveliness_changed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromRtiddsToHmw(status,
                                                                                  &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_liveliness_changed)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_requested_deadline_missed(
    void* listener_data, DDS_DataReader* reader, const DDS_RequestedDeadlineMissedStatus* status)
{
    hmw_subscriber_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(listener_data);
    if (callbacks->on_requested_deadline_missed == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_requested_deadline_missed - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_requested_deadline_missed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromRtiddsToHmw(
        status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_requested_deadline_missed)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_requested_incompatible_qos(
    void* listener_data, DDS_DataReader* reader, const DDS_RequestedIncompatibleQosStatus* status)
{
    hmw_subscriber_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(listener_data);
    if (callbacks->on_requested_incompatible_qos == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_requested_incompatible_qos - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_requested_incompatible_qos_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromRtiddsToHmw(
        status, &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_requested_incompatible_qos)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_subscription_matched(void* listener_data,
                                                     DDS_DataReader* reader,
                                                     const DDS_SubscriptionMatchedStatus* status)
{
    hmw_subscriber_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_subscriber_listener_callbacks_t*>(listener_data);
    if (callbacks->on_subscription_matched == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_subscription_matched - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_subscription_matched_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromRtiddsToHmw(status,
                                                                                    &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_subscription_matched)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_data_on_readers_dummy(void* listener_data, DDS_Subscriber* sub) {}
void SubscriberListenerImpl::on_requested_deadline_missed_dummy(
    void* listener_data, DDS_DataReader* reader, const DDS_RequestedDeadlineMissedStatus* status)
{
}
void SubscriberListenerImpl::on_requested_incompatible_qos_dummy(
    void* listener_data, DDS_DataReader* reader, const DDS_RequestedIncompatibleQosStatus* status)
{
}
void SubscriberListenerImpl::on_sample_rejected_dummy(void* listener_data,
                                                      DDS_DataReader* reader,
                                                      const DDS_SampleRejectedStatus* status)
{
}
void SubscriberListenerImpl::on_liveliness_changed_dummy(void* listener_data,
                                                         DDS_DataReader* reader,
                                                         const DDS_LivelinessChangedStatus* status)
{
}
void SubscriberListenerImpl::on_data_available_dummy(void* listener_data, DDS_DataReader* reader) {}
void SubscriberListenerImpl::on_subscription_matched_dummy(
    void* listener_data, DDS_DataReader* reader, const DDS_SubscriptionMatchedStatus* status)
{
}
void SubscriberListenerImpl::on_sample_lost_dummy(void* listener_data,
                                                  DDS_DataReader* reader,
                                                  const DDS_SampleLostStatus* status)
{
}
