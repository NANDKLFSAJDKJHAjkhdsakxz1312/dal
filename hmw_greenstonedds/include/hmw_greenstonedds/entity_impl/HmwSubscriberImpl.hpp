/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#ifndef _HMW_SUBSCRIBER_IMPL_HPP_
#define _HMW_SUBSCRIBER_IMPL_HPP_

#include "hmw_greenstonedds/utils/ReferenceCount.hpp"
#include "hmw_greenstonedds/listener_impl/SubscriberListenerImpl.hpp"
#include <greenstoneDDS/dcps/sub/Subscriber.h>

class HmwSubscriberImpl
{
public:
    explicit HmwSubscriberImpl(dds::sub::Subscriber* gsdds_sub,
                               SubscriberListenerImpl* listener);

    ~HmwSubscriberImpl();

    dds::sub::Subscriber*& GsddsSubscriber();

private:
    SubscriberListenerImpl* listener_ = nullptr;
    dds::sub::Subscriber* gsdds_sub_ = nullptr;
};

#endif  // _HMW_SUBSCRIBER_IMPL_HPP_