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

#include "hmw_cyclonedds/entity_impl/HmwDomainParticipantImpl.hpp"

HmwDomainParticipantImpl::HmwDomainParticipantImpl(dds_entity_t cyclone_participant,
                                                   DomainParticipantListenerImpl* listener)
{
    cyclone_participant_ = cyclone_participant;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

HmwDomainParticipantImpl::~HmwDomainParticipantImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

dds_entity_t HmwDomainParticipantImpl::CycloneddsDomainParticipant()
{
    return cyclone_participant_;
}

hmw_ret_t HmwDomainParticipantImpl::SetDomainFromConf(dds_entity_t domain_from_conf)
{
    if (domain_from_conf < 0) {
        return HMW_RETCODE_ERROR;
    }
    domain_from_conf_ = domain_from_conf;
    return HMW_RETCODE_OK;
}

hmw_ret_t HmwDomainParticipantImpl::DestroyDomainFromConf()
{
    if (domain_from_conf_ > 0) {
        if (dds_delete(domain_from_conf_) != DDS_RETCODE_OK) {
            return HMW_RETCODE_ERROR;
        }
    }
    return HMW_RETCODE_OK;
}