/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_cyclonedds/entity_impl/DalTopicImpl.hpp"

DalTopicImpl::DalTopicImpl(dds_entity_t cyclone_topic, TopicListenerImpl* listener)
{
    cyclone_topic_ = cyclone_topic;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalTopicImpl::~DalTopicImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

dds_entity_t DalTopicImpl::CycloneddsTopic()
{
    return cyclone_topic_;
}