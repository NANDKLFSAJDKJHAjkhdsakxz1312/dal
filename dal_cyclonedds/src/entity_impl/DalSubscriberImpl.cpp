/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_cyclonedds/entity_impl/DalSubscriberImpl.hpp"

DalSubscriberImpl::DalSubscriberImpl(dds_entity_t cyclone_sub, SubscriberListenerImpl* listener)
{
    cyclone_sub_ = cyclone_sub;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalSubscriberImpl::~DalSubscriberImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

dds_entity_t DalSubscriberImpl::CycloneddsSubscriber()
{
    return cyclone_sub_;
}