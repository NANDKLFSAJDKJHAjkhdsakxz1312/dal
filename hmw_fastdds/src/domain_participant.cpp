/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include <iostream>
#include <atomic>

#include "hmw/allocator.h"
#include "hmw/error_handling.h"
#include "hmw/domain_participant.h"

#include "hmw_fastdds/StatusConverter.hpp"
#include "hmw_fastdds/StatusMaskConverter.hpp"
#include "hmw_fastdds/QosConverter.hpp"
#include "hmw_fastdds/RetTypeConverter.hpp"
#include "hmw_fastdds/DomainParticipantListenerImpl.hpp"
#include "hmw_fastdds/HmwDomainParticipantImpl.hpp"

#include <fastdds/dds/domain/DomainParticipantFactory.hpp>

using namespace eprosima::fastdds::dds;

// PARTICIPANT
hmw_domain_participant_listener_t * 
hmw_create_domain_participant_listener(hmw_domain_participant_listener_callbacks_t * callbacks)
{
    hmw_domain_participant_listener_t * listener = hmw_domain_participant_listener_allocate();
    listener->handle_ = (void *)(new DomainParticipantListenerImpl(*callbacks));
    return listener;
}

hmw_ret_t hmw_delete_domain_participant_listener(hmw_domain_participant_listener_t * listener)
{
    DomainParticipantListenerImpl* f_listener_impl =
        (DomainParticipantListenerImpl *)((hmw_domain_participant_listener_t *)listener->handle_);
    if (f_listener_impl->ref_count.Get() > 0){
        std::cerr <<
            "[hmw][ERROR]: can't delete domain participant listener because it's entity still exist."
            << std::endl;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete((hmw_domain_participant_listener_t *)listener->handle_);
    hmw_domain_participant_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_domain_participant_t * hmw_create_domain_participant(
    hmw_domain_id domain_id,
    hmw_domain_participant_qos_t * qos,
    hmw_domain_participant_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_domain_participant_t * participant = hmw_domain_participant_allocate();

    DomainParticipantQos f_qos;
    ret = QosConverter::GetInstance()->
        ConvertParticipantQosFromHmwToFastdds(qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    DomainParticipantListenerImpl * f_listener =
        listener ? (DomainParticipantListenerImpl *)listener->handle_ : nullptr;

    DomainParticipant * f_dp = DomainParticipantFactory::get_instance()->create_participant(
        domain_id, f_qos, f_listener, f_mask);
    if (f_dp) {
        participant->handle_ = new HmwDomainParticipantImpl(f_dp, f_listener);
    }

    return participant;
}

hmw_ret_t hmw_delete_domain_participant(hmw_domain_participant_t * participant)
{
    DomainParticipant * f_dp =
        ((HmwDomainParticipantImpl *)participant->handle_)->fastddsDomainParticipant();
    ReturnCode_t fret = DomainParticipantFactory::get_instance()->delete_participant(f_dp);

    hmw_ret_t hret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    delete ((HmwDomainParticipantImpl *)participant->handle_);
    hmw_domain_participant_free(participant);
    return HMW_RETCODE_OK;
}
