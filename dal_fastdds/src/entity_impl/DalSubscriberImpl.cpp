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

#include "dal_fastdds/entity_impl/DalSubscriberImpl.hpp"

DalSubscriberImpl::DalSubscriberImpl(Subscriber* fastdds_sub, SubscriberListenerImpl* listener)
{
    fastdds_sub_ = fastdds_sub;
    listener_ = listener;
}

DalSubscriberImpl::~DalSubscriberImpl()
{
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