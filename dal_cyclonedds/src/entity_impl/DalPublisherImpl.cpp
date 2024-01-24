/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_cyclonedds/entity_impl/DalPublisherImpl.hpp"

DalPublisherImpl::DalPublisherImpl(dds_entity_t cyclone_pub, PublisherListenerImpl* listener)
{
    cyclone_pub_ = cyclone_pub;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalPublisherImpl::~DalPublisherImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

dds_entity_t DalPublisherImpl::CycloneddsPublisher()
{
    return cyclone_pub_;
}