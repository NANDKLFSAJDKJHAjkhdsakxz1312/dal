/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
*/

#ifndef _HMW_CYCLONEDDS_HMW_DOMAINPARTICIPANT_IMPL_HPP_
#define _HMW_CYCLONEDDS_HMW_DOMAINPARTICIPANT_IMPL_HPP_

#include "cyclonedds/dds/dds.h"
#include "hmw_cyclonedds/utils/ReferenceCount.hpp"
#include "hmw_cyclonedds/listener_impl/DomainParticipantListenerImpl.hpp"

class HmwDomainParticipantImpl
{
public:
    explicit HmwDomainParticipantImpl(dds_entity_t cyclone_participant,
                                      DomainParticipantListenerImpl* listener);
    ~HmwDomainParticipantImpl();

    dds_entity_t CycloneddsDomainParticipant();
    hmw_ret_t SetDomainFromConf(dds_entity_t domain_from_conf);
    hmw_ret_t DestroyDomainFromConf();

private:
    DomainParticipantListenerImpl* listener_ = nullptr;
    dds_entity_t domain_from_conf_ = -1;
    dds_entity_t cyclone_participant_ = -1;
};

#endif  // _HMW_CYCLONEDDS_HMW_DOMAINPARTICIPANT_IMPL_HPP_