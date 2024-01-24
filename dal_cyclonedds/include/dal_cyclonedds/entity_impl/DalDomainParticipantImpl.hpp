/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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