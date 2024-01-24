/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_rticonnextdds/entity_impl/DalPublisherImpl.hpp"

DalPublisherImpl::DalPublisherImpl(DDS_Publisher *rti_pub, PublisherListenerImpl* listener)
{
    this->rti_pub_ = rti_pub;
    this->listener_ = listener;
    if (this->listener_)
        this->listener_->ref_count_.Increase();
}

DalPublisherImpl::~DalPublisherImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_Publisher* DalPublisherImpl::RtiddsPublisher()
{
    return this->rti_pub_;
}