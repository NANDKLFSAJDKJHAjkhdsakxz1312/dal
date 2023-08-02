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

#include "hmw_rticonnextdds/entity_impl/HmwDomainParticipantImpl.hpp"

HmwDomainParticipantImpl::HmwDomainParticipantImpl(DDS_DomainParticipant *rti_participant,
                                                   DomainParticipantListenerImpl* listener)
{
    this->rti_participant_ = rti_participant;
    this->listener_ = listener;
    if (this->listener_)
        this->listener_->ref_count_.Increase();
}

HmwDomainParticipantImpl::~HmwDomainParticipantImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_DomainParticipant* HmwDomainParticipantImpl::RtiddsDomainParticipant()
{
    return this->rti_participant_;
}

hmw_ret_t HmwDomainParticipantImpl::SetDomainFromConf(DDS_DomainParticipant* domain_from_conf)
{
    if (domain_from_conf < 0) {
        return HMW_RETCODE_ERROR;
    }
    this->domain_from_conf_ = domain_from_conf;
    return HMW_RETCODE_OK;
}

hmw_ret_t HmwDomainParticipantImpl::DestroyDomainFromConf()
{
    return HMW_RETCODE_OK;
}

void HmwDomainParticipantImpl::set_participant_monitor(std::thread &th)
{
    participant_monitor_thread_ = std::move<std::thread&>(th);
}

void HmwDomainParticipantImpl::enable_participant_monitor()
{
    participant_monitor_thread_flag_.store(true);
}

using namespace std::chrono_literals;

void HmwDomainParticipantImpl::disable_participant_monitor()
{
    participant_monitor_thread_flag_.store(false);
    if(participant_monitor_thread_.joinable()) {
        participant_monitor_thread_.join();
    }
}

std::atomic_bool& HmwDomainParticipantImpl::get_participant_monitor_flag()
{
    return participant_monitor_thread_flag_;
}

hmw_participant_monitor_callback HmwDomainParticipantImpl::get_monitor_callback()
{
    return this->listener_->get_participant_monitor_callback();
}

void* HmwDomainParticipantImpl::get_monitor_callback_data()
{
    return this->listener_->get_participant_monitor_callback_data();
}
