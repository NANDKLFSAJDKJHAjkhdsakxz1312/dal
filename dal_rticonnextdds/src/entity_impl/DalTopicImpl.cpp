/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_rticonnextdds/entity_impl/DalTopicImpl.hpp"

DalTopicImpl::DalTopicImpl(DDS_Topic *rti_topic, TopicListenerImpl* listener)
{
    this->rti_topic_ = rti_topic;
    this->listener_ = listener;
    if (this->listener_)
        this->listener_->ref_count_.Increase();
}

DalTopicImpl::~DalTopicImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_Topic* DalTopicImpl::RtiddsTopic()
{
    return this->rti_topic_;
}