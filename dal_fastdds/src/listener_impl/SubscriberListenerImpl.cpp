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

#include "dal_fastdds/listener_impl/SubscriberListenerImpl.hpp"
#include "dal_fastdds/entity_impl/DalSubscriberImpl.hpp"
#include "dal_fastdds/entity_impl/DalDataReaderImpl.hpp"
#include "dal_fastdds/utils/log.hpp"
#include "dal_fastdds/utils/EntityMappingManager.hpp"

SubscriberListenerImpl::SubscriberListenerImpl(dal_subscriber_listener_callbacks_t callbacks)
    : callbacks_(callbacks)
{
}

SubscriberListenerImpl::~SubscriberListenerImpl() {}

void SubscriberListenerImpl::on_data_on_readers(Subscriber* sub)
{
    if (callbacks_.on_data_on_readers == nullptr)
        return;

    dal_subscriber_t* dal_sub = EntityMappingManager::GetInstance()->GetSubscriber(sub);
    if (!dal_sub) {
        LOG_ERROR() << "Subscriber on_data_on_readers - GetSubscriber failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks_.data_;
    (callbacks_.on_data_on_readers)(dal_sub, data);
}

void SubscriberListenerImpl::on_sample_lost(DataReader* reader, const SampleLostStatus& status)
{
    if (callbacks_.on_sample_lost == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "Subscriber on_sample_lost - GetDataReader failed." << LOG_ENDL;
        return;
    }

    dal_sample_lost_status_t dal_status;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromFastddsToDal(&status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_lost)(dal_reader, &dal_status, data);
}

void SubscriberListenerImpl::on_data_available(DataReader* reader)
{
    if (callbacks_.on_data_available == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "Subscriber on_data_available - GetDataReader failed." << LOG_ENDL;
        return;
    }

    void* data = callbacks_.data_;
    (callbacks_.on_data_available)(dal_reader, data);
}

void SubscriberListenerImpl::on_sample_rejected(DataReader* reader,
                                                const SampleRejectedStatus& status)
{
    if (callbacks_.on_sample_rejected == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "Subscriber on_sample_rejected - GetDataReader failed." << LOG_ENDL;
        return;
    }

    dal_sample_rejected_status_t dal_status;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromFastddsToDal(&status,
                                                                                &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_sample_rejected)(dal_reader, &dal_status, data);
}

void SubscriberListenerImpl::on_liveliness_changed(DataReader* reader,
                                                   const LivelinessChangedStatus& status)
{
    if (callbacks_.on_liveliness_changed == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "Subscriber on_liveliness_changed - GetDataReader failed." << LOG_ENDL;
        return;
    }

    dal_liveliness_changed_status_t dal_status;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromFastddsToDal(&status,
                                                                                   &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_changed)(dal_reader, &dal_status, data);
}

void SubscriberListenerImpl::on_requested_deadline_missed(DataReader* reader,
                                                          const DeadlineMissedStatus& status)
{
    if (callbacks_.on_requested_deadline_missed == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "Subscriber on_requested_deadline_missed - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    dal_requested_deadline_missed_status_t dal_status;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromFastddsToDal(
        &status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_deadline_missed)(dal_reader, &dal_status, data);
}

void SubscriberListenerImpl::on_requested_incompatible_qos(
    DataReader* reader, const RequestedIncompatibleQosStatus& status)
{
    if (callbacks_.on_requested_incompatible_qos == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "Subscriber on_requested_incompatible_qos - GetDataReader failed."
                    << LOG_ENDL;
        return;
    }

    dal_requested_incompatible_qos_status_t dal_status;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromFastddsToDal(
        &status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_requested_incompatible_qos)(dal_reader, &dal_status, data);
}

void SubscriberListenerImpl::on_subscription_matched(DataReader* reader,
                                                     const SubscriptionMatchedStatus& info)
{
    if (callbacks_.on_subscription_matched == nullptr)
        return;

    dal_datareader_t* dal_reader = EntityMappingManager::GetInstance()->GetDataReader(reader);
    if (!dal_reader) {
        LOG_ERROR() << "Subscriber on_subscription_matched - GetDataReader failed." << LOG_ENDL;
        return;
    }

    dal_subscription_matched_status_t dal_status;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromFastddsToDal(&info,
                                                                                     &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_subscription_matched)(dal_reader, &dal_status, data);
}