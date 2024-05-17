/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "dal_fastdds/entity_impl/DalTopicImpl.hpp"

DalTopicImpl::DalTopicImpl(Topic* fastdds_topic, TopicListenerImpl* listener)
{
    fastdds_topic_ = fastdds_topic;
    listener_ = listener;
}

DalTopicImpl::~DalTopicImpl()
{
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