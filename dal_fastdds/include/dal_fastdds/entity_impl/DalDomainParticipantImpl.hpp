/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_DOMAINPARTICIPANT_IMPL_HPP_
#define _DAL_FASTDDS_DAL_DOMAINPARTICIPANT_IMPL_HPP_

#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/listener_impl/DomainParticipantListenerImpl.hpp"
#include <fastdds/dds/domain/DomainParticipant.hpp>

using namespace eprosima::fastdds::dds;

class DalDomainParticipantImpl
{
public:
    explicit DalDomainParticipantImpl(DomainParticipant* fastdds_participant,
                                      DomainParticipantListenerImpl* listener);
    ~DalDomainParticipantImpl();

    DomainParticipant*& FastddsDomainParticipant();

private:
    DomainParticipantListenerImpl* listener_ = nullptr;
    DomainParticipant* fastdds_participant_ = nullptr;
};

#endif  // _DAL_FASTDDS_DAL_DOMAINPARTICIPANT_IMPL_HPP_