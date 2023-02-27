/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#ifndef _HMW_DOMAINPARTICIPANT_IMPL_HPP_
#define _HMW_DOMAINPARTICIPANT_IMPL_HPP_

#include "hmw_fastdds/ref_count.h"
#include "hmw_fastdds/entity_impl.h"
#include "hmw_fastdds/DomainParticipantListenerImpl.hpp"

#include <fastdds/dds/domain/DomainParticipant.hpp>

using namespace eprosima::fastdds::dds;

class HmwDomainParticipantImpl : public EntityImpl
{
public:
    explicit HmwDomainParticipantImpl(
        DomainParticipant * fastdds_participant,
        DomainParticipantListenerImpl * listener);

    ~HmwDomainParticipantImpl();

    DomainParticipant *& fastddsDomainParticipant();

private:
    DomainParticipantListenerImpl * listener_ = nullptr;
    DomainParticipant * fastdds_participant_ = nullptr;
};

#endif  // _HMW_DOMAINPARTICIPANT_IMPL_HPP_