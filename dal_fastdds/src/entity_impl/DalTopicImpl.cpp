/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/entity_impl/DalTopicImpl.hpp"

DalTopicImpl::DalTopicImpl(Topic* fastdds_topic, TopicListenerImpl* listener)
{
    fastdds_topic_ = fastdds_topic;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalTopicImpl::~DalTopicImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

Topic*& DalTopicImpl::FastddsTopic()
{
    return fastdds_topic_;
}

DomainParticipant*& DalTopicImpl::FastddsDomainParticipant()
{
    return fastdds_participant_;
}

void DalTopicImpl::SetFastddsDomainParticipant(DomainParticipant*& participant)
{
    fastdds_participant_ = participant;
}