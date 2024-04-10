/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/entity_impl/DalSubscriberImpl.hpp"

DalSubscriberImpl::DalSubscriberImpl(Subscriber* fastdds_sub, SubscriberListenerImpl* listener)
{
    fastdds_sub_ = fastdds_sub;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalSubscriberImpl::~DalSubscriberImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

Subscriber*& DalSubscriberImpl::FastddsSubscriber()
{
    return fastdds_sub_;
}

DomainParticipant*& DalSubscriberImpl::FastddsDomainParticipant()
{
    return fastdds_participant_;
}

void DalSubscriberImpl::SetFastddsDomainParticipant(DomainParticipant*& participant)
{
    fastdds_participant_ = participant;
}