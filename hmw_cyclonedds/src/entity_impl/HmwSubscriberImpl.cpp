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

#include "hmw_cyclonedds/entity_impl/HmwSubscriberImpl.hpp"

HmwSubscriberImpl::HmwSubscriberImpl(dds_entity_t cyclone_sub, SubscriberListenerImpl* listener)
{
    cyclone_sub_ = cyclone_sub;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

HmwSubscriberImpl::~HmwSubscriberImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

dds_entity_t HmwSubscriberImpl::CycloneddsSubscriber()
{
    return cyclone_sub_;
}