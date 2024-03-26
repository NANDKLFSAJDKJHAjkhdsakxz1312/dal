/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_rticonnextdds/entity_impl/DalSubscriberImpl.hpp"

DalSubscriberImpl::DalSubscriberImpl(DDS_Subscriber *rti_sub, SubscriberListenerImpl* listener)
{
    this->rti_sub_ = rti_sub;
    this->listener_ = listener;
    if (this->listener_)
        this->listener_->ref_count_.Increase();
}

DalSubscriberImpl::~DalSubscriberImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_Subscriber* DalSubscriberImpl::RtiddsSubscriber()
{
    return this->rti_sub_;
}