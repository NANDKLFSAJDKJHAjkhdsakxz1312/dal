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

#include "dal_fastdds/entity_impl/DalDomainParticipantImpl.hpp"

DalDomainParticipantImpl::DalDomainParticipantImpl(DomainParticipant* fastdds_participant,
                                                   DomainParticipantListenerImpl* listener)
{
    fastdds_participant_ = fastdds_participant;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalDomainParticipantImpl::~DalDomainParticipantImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

DomainParticipant*& DalDomainParticipantImpl::FastddsDomainParticipant()
{
    return fastdds_participant_;
}