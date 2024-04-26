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

#include "dal_cyclonedds/entity_impl/DalDomainParticipantImpl.hpp"

DalDomainParticipantImpl::DalDomainParticipantImpl(dds_entity_t cyclone_participant,
                                                   DomainParticipantListenerImpl* listener)
{
    cyclone_participant_ = cyclone_participant;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalDomainParticipantImpl::~DalDomainParticipantImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

dds_entity_t DalDomainParticipantImpl::CycloneddsDomainParticipant()
{
    return cyclone_participant_;
}

dal_ret_t DalDomainParticipantImpl::SetDomainFromConf(dds_entity_t domain_from_conf)
{
    if (domain_from_conf < 0) {
        return DAL_RETCODE_ERROR;
    }
    domain_from_conf_ = domain_from_conf;
    return DAL_RETCODE_OK;
}
