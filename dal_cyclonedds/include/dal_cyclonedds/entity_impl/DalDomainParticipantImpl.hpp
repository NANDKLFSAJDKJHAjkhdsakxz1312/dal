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

#ifndef _DAL_CYCLONEDDS_DAL_DOMAINPARTICIPANT_IMPL_HPP_
#define _DAL_CYCLONEDDS_DAL_DOMAINPARTICIPANT_IMPL_HPP_

#include "dds/dds.h"
#include "dal_cyclonedds/utils/ReferenceCount.hpp"
#include "dal_cyclonedds/listener_impl/DomainParticipantListenerImpl.hpp"

class DalDomainParticipantImpl
{
public:
    explicit DalDomainParticipantImpl(dds_entity_t cyclone_participant,
                                      DomainParticipantListenerImpl* listener);
    ~DalDomainParticipantImpl();

    dds_entity_t CycloneddsDomainParticipant();
    dal_ret_t SetDomainFromConf(dds_entity_t domain_from_conf);

private:
    DomainParticipantListenerImpl* listener_ = nullptr;
    dds_entity_t domain_from_conf_ = -1;
    dds_entity_t cyclone_participant_ = -1;
};

#endif  // _DAL_CYCLONEDDS_DAL_DOMAINPARTICIPANT_IMPL_HPP_