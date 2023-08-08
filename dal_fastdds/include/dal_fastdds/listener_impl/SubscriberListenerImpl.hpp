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

#ifndef _DAL_FASTDDS_SUBSCRIBER_LISTENER_IMPL_HPP_
#define _DAL_FASTDDS_SUBSCRIBER_LISTENER_IMPL_HPP_

#include "dal/topic.h"
#include "dal/subscriber.h"
#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/converter/StatusConverter.hpp"

#include <fastdds/dds/subscriber/SubscriberListener.hpp>

using namespace eprosima::fastdds::dds;

class SubscriberListenerImpl : public SubscriberListener
{
public:
    explicit SubscriberListenerImpl(dal_subscriber_listener_callbacks_t callbacks);
    ~SubscriberListenerImpl() override;

    void on_data_on_readers(Subscriber* sub);

    void on_sample_lost(DataReader* reader, const SampleLostStatus& status) override;

    void on_data_available(DataReader* reader);

    void on_sample_rejected(DataReader* reader, const SampleRejectedStatus& status) override;

    void on_liveliness_changed(DataReader* reader, const LivelinessChangedStatus& status) override;

    void on_requested_deadline_missed(DataReader* reader,
                                      const DeadlineMissedStatus& status) override;

    void on_requested_incompatible_qos(DataReader* reader,
                                       const RequestedIncompatibleQosStatus& status) override;

    void on_subscription_matched(DataReader* reader,
                                 const SubscriptionMatchedStatus& info) override;

    ReferenceCount ref_count_;

private:
    dal_subscriber_listener_callbacks_t callbacks_;
};

#endif  // _DAL_FASTDDS_SUBSCRIBER_LISTENER_IMPL_HPP_