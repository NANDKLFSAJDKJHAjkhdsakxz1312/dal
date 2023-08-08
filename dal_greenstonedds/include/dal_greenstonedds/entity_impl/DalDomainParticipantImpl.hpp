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

#ifndef _DAL_DOMAINPARTICIPANT_IMPL_HPP_
#define _DAL_DOMAINPARTICIPANT_IMPL_HPP_

#include <greenstoneDDS/dcps/domain/DomainParticipantFactory.h>
#include <greenstoneDDS/dcps/domain/DomainParticipant.h>
#include "dal_greenstonedds/utils/ReferenceCount.hpp"
#include "dal_greenstonedds/listener_impl/DomainParticipantListenerImpl.hpp"

using namespace dds::domain;

class DalDomainParticipantImpl
{
public:
    explicit DalDomainParticipantImpl(DomainParticipant* gsdds_participant,
                                      DomainParticipantListenerImpl* listener);
    ~DalDomainParticipantImpl();

    DomainParticipant*& GsddsDomainParticipant();

private:
    DomainParticipantListenerImpl* listener_ = nullptr;
    DomainParticipant* gsdds_participant_ = nullptr;
};

#endif  // _DAL_DOMAINPARTICIPANT_IMPL_HPP_