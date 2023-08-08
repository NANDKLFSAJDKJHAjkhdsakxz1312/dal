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
