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

#include "hmw_fastdds/listener_impl/SubscriberListenerImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwSubscriberImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwDataReaderImpl.hpp"
#include "hmw_fastdds/utils/log.hpp"
#include "hmw_fastdds/utils/EntityMappingManager.hpp"

SubscriberListenerImpl::SubscriberListenerImpl(hmw_subscriber_listener_callbacks_t callbacks)
    : callbacks_(callbacks)
{
}

SubscriberListenerImpl::~SubscriberListenerImpl() {}

void SubscriberListenerImpl::on_data_on_readers(Subscriber* sub)
{
    if (callbacks_.on_data_on_readers == nullptr)
        return;

    hmw_subscriber_t* hmw_sub = EntityMappingManager::GetInstance()->GetSubscriber(sub);
    if (!hmw_sub) {
        LOG_ERROR() << "Subscriber on_data_on_readers - GetSubscriber failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks_.data_;
    (callbacks_.on_data_on_readers)(hmw_sub, data);
}

void SubscriberListenerImpl::on_sample_lost(DataReader* reader, const SampleLostStatus& status)
{
    if (callbacks_.on_sample_lost == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_sample_lost - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_sample_lost_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromFastddsToHmw(&status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_lost)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_data_available(DataReader* reader)
{
    if (callbacks_.on_data_available == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_data_available - GetDataReader failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks_.data_;
    (callbacks_.on_data_available)(hmw_reader, data);
}

void SubscriberListenerImpl::on_sample_rejected(DataReader* reader,
                                                const SampleRejectedStatus& status)
{
    if (callbacks_.on_sample_rejected == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_sample_rejected - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_sample_rejected_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromFastddsToHmw(&status,
                                                                                &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_rejected)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_liveliness_changed(DataReader* reader,
                                                   const LivelinessChangedStatus& status)
{
    if (callbacks_.on_liveliness_changed == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_liveliness_changed - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_liveliness_changed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromFastddsToHmw(&status,
                                                                                   &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_changed)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_requested_deadline_missed(DataReader* reader,
                                                          const DeadlineMissedStatus& status)
{
    if (callbacks_.on_requested_deadline_missed == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_requested_deadline_missed - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_requested_deadline_missed_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromFastddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_deadline_missed)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_requested_incompatible_qos(
    DataReader* reader, const RequestedIncompatibleQosStatus& status)
{
    if (callbacks_.on_requested_incompatible_qos == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_requested_incompatible_qos - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    hmw_requested_incompatible_qos_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromFastddsToHmw(
        &status, &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_incompatible_qos)(hmw_reader, &hmw_status, data);
}

void SubscriberListenerImpl::on_subscription_matched(DataReader* reader,
                                                     const SubscriptionMatchedStatus& info)
{
    if (callbacks_.on_subscription_matched == nullptr)
        return;

    hmw_datareader_t* hmw_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!hmw_reader) {
        LOG_ERROR() << "Subscriber on_subscription_matched - GetDataReader failed." << LOG_ENDL;
        return;
    }

    hmw_subscription_matched_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromFastddsToHmw(&info,
                                                                                     &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_subscription_matched)(hmw_reader, &hmw_status, data);
}