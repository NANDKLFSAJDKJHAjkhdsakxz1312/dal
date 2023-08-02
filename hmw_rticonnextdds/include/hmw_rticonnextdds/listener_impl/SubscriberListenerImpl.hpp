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

#ifndef _HMW_RTICONNEXTDDS_SUBSCRIBER_LISTENER_IMPL_HPP_
#define _HMW_RTICONNEXTDDS_SUBSCRIBER_LISTENER_IMPL_HPP_

#include "ndds/ndds_c.h"
// #include "ndds/ndds_cpp.h"
#include "hmw/topic.h"
#include "hmw/subscriber.h"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"

class SubscriberListenerImpl
{
public:
    SubscriberListenerImpl(hmw_subscriber_listener_callbacks_t callbacks);
    ~SubscriberListenerImpl();

    ReferenceCount ref_count_;

    DDS_SubscriberListener* getListener();

    static void on_data_on_readers(void* listener_data, DDS_Subscriber* sub);
    static void on_requested_deadline_missed(void* listener_data,
                                             DDS_DataReader* reader,
                                             const DDS_RequestedDeadlineMissedStatus* status);
    static void on_requested_incompatible_qos(void* listener_data,
                                              DDS_DataReader* reader,
                                              const DDS_RequestedIncompatibleQosStatus* status);
    static void on_sample_rejected(void* listener_data,
                                   DDS_DataReader* reader,
                                   const DDS_SampleRejectedStatus* status);
    static void on_liveliness_changed(void* listener_data,
                                      DDS_DataReader* reader,
                                      const DDS_LivelinessChangedStatus* status);
    static void on_data_available(void* listener_data, DDS_DataReader* reader);
    static void on_subscription_matched(void* listener_data,
                                        DDS_DataReader* reader,
                                        const DDS_SubscriptionMatchedStatus* status);
    static void
    on_sample_lost(void* listener_data, DDS_DataReader* reader, const DDS_SampleLostStatus* status);

    static void on_data_on_readers_dummy(void* listener_data, DDS_Subscriber* sub);
    static void on_requested_deadline_missed_dummy(void* listener_data,
                                                   DDS_DataReader* reader,
                                                   const DDS_RequestedDeadlineMissedStatus* status);
    static void
    on_requested_incompatible_qos_dummy(void* listener_data,
                                        DDS_DataReader* reader,
                                        const DDS_RequestedIncompatibleQosStatus* status);
    static void on_sample_rejected_dummy(void* listener_data,
                                         DDS_DataReader* reader,
                                         const DDS_SampleRejectedStatus* status);
    static void on_liveliness_changed_dummy(void* listener_data,
                                            DDS_DataReader* reader,
                                            const DDS_LivelinessChangedStatus* status);
    static void on_data_available_dummy(void* listener_data, DDS_DataReader* reader);
    static void on_subscription_matched_dummy(void* listener_data,
                                              DDS_DataReader* reader,
                                              const DDS_SubscriptionMatchedStatus* status);
    static void on_sample_lost_dummy(void* listener_data,
                                     DDS_DataReader* reader,
                                     const DDS_SampleLostStatus* status);

private:
    hmw_subscriber_listener_callbacks_t callbacks_;
    DDS_SubscriberListener* rti_sub_listener_ = nullptr;
};

#endif  // _HMW_RTICONNEXTDDS_SUBSCRIBER_LISTENER_IMPL_HPP_;