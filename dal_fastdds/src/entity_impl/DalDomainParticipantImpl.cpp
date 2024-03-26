/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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