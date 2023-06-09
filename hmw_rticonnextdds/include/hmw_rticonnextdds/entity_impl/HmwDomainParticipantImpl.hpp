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

#ifndef _HMW_RTICONNEXTDDS_HMW_DOMAINPARTICIPANT_IMPL_HPP_
#define _HMW_RTICONNEXTDDS_HMW_DOMAINPARTICIPANT_IMPL_HPP_

#include "ndds/ndds_cpp.h"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"
#include "hmw_rticonnextdds/listener_impl/DomainParticipantListenerImpl.hpp"

class HmwDomainParticipantImpl
{
public:
    explicit HmwDomainParticipantImpl(DDSDomainParticipant *rti_participant,
                                      DomainParticipantListenerImpl* listener);
    ~HmwDomainParticipantImpl();

    DDSDomainParticipant* RtiddsDomainParticipant();
    hmw_ret_t SetDomainFromConf(DDSDomainParticipant *domain_from_conf);
    hmw_ret_t DestroyDomainFromConf();

private:
    DomainParticipantListenerImpl* listener_ = nullptr;
    DDSDomainParticipant *domain_from_conf_ = nullptr;
    DDSDomainParticipant *rti_participant_ = nullptr;
};

#endif  // _HMW_RTICONNEXTDDS_HMW_DOMAINPARTICIPANT_IMPL_HPP_