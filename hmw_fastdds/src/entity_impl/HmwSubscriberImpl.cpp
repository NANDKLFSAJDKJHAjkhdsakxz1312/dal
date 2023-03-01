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

#include "hmw_fastdds/entity_impl/HmwSubscriberImpl.hpp"

HmwSubscriberImpl::HmwSubscriberImpl(Subscriber* fastdds_sub,
                                     SubscriberListenerImpl* listener)
{
    fastdds_sub_ = fastdds_sub;
    listener_ = listener;
    if (listener_)
        listener_->ref_count.Increase();
}

HmwSubscriberImpl::~HmwSubscriberImpl()
{
    if (listener_)
        listener_->ref_count.Decrease();
}

Subscriber*& HmwSubscriberImpl::fastddsSubscriber()
{
    return fastdds_sub_;
}