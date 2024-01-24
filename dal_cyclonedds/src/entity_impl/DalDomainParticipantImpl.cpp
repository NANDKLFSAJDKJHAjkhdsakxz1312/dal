/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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
