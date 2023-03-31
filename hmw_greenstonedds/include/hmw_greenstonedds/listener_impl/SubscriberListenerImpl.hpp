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

#ifndef _SUBSCRIBER_LISTENER_IMPL_HPP_
#define _SUBSCRIBER_LISTENER_IMPL_HPP_

#include "hmw/topic.h"
#include "hmw/subscriber.h"
#include "hmw_greenstonedds/utils/ReferenceCount.hpp"
#include "hmw_greenstonedds/converter/StatusConverter.hpp"
#include <greenstoneDDS/dcps/sub/SubscriberListener.h>

class SubscriberListenerImpl : public dds::sub::SubscriberListener
{
public:
    typedef dds::sub::DataReader* DataReader_out;

public:
    explicit SubscriberListenerImpl(hmw_subscriber_listener_callbacks_t callbacks);

    ~SubscriberListenerImpl() override;

    void on_data_on_readers(dds::sub::Subscriber_ptr subscriber);

    void on_sample_lost(DataReader_out reader,
                        dds::core::status::SampleLostStatus& status) override;

    void on_data_available(DataReader_out reader);

    void on_sample_rejected(DataReader_out reader,
                            dds::core::status::SampleRejectedStatus& status) override;

    void on_liveliness_changed(DataReader_out reader,
                               dds::core::status::LivelinessChangedStatus& status) override;

    void
    on_requested_deadline_missed(DataReader_out reader,
                                 dds::core::status::RequestedDeadlineMissedStatus& status) override;

    void on_requested_incompatible_qos(
        DataReader_out reader, dds::core::status::RequestedIncompatibleQosStatus& status) override;

    void on_subscription_matched(DataReader_out reader,
                                 dds::core::status::SubscriptionMatchedStatus& status) override;

    ReferenceCount ref_count_;

private:
    hmw_subscriber_listener_callbacks_t callbacks_;
};

#endif  // _SUBSCRIBER_LISTENER_IMPL_HPP_