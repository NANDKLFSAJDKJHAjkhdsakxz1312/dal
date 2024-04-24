/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/entity_impl/DalPublisherImpl.hpp"

DalPublisherImpl::DalPublisherImpl(Publisher* fastdds_pub, PublisherListenerImpl* listener)
{
    fastdds_pub_ = fastdds_pub;
    listener_ = listener;
}

DalPublisherImpl::~DalPublisherImpl()
{
}

Publisher*& DalPublisherImpl::FastddsPublisher()
{
    return fastdds_pub_;
}

DomainParticipant*& DalPublisherImpl::FastddsDomainParticipant()
{
    return fastdds_participant_;
}

void DalPublisherImpl::SetFastddsDomainParticipant(DomainParticipant*& participant)
{
    fastdds_participant_ = participant;
}
