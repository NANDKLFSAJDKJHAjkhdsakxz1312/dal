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

#include <chrono>
#include <thread>
#include "ndds/ndds_c.h"
// #include "ndds/ndds_cpp.h"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"
#include "hmw_rticonnextdds/listener_impl/DomainParticipantListenerImpl.hpp"

struct rti_participant_monitor_callback_info_s {
    hmw_participant_monitor_callback callback;
    void *data;
};

class HmwDomainParticipantImpl
{
public:
    explicit HmwDomainParticipantImpl(DDS_DomainParticipant *rti_participant,
                                      DomainParticipantListenerImpl* listener);
    ~HmwDomainParticipantImpl();

    DDS_DomainParticipant* RtiddsDomainParticipant();
    hmw_ret_t SetDomainFromConf(DDS_DomainParticipant *domain_from_conf);
    hmw_ret_t DestroyDomainFromConf();

    void set_participant_monitor(std::thread &th);
    void enable_participant_monitor();
    void disable_participant_monitor();
    std::atomic_bool& get_participant_monitor_flag();
    hmw_participant_monitor_callback get_monitor_callback();
    void* get_monitor_callback_data();

private:
    DomainParticipantListenerImpl* listener_ = nullptr;
    DDS_DomainParticipant *domain_from_conf_ = nullptr;
    DDS_DomainParticipant *rti_participant_ = nullptr;

    rti_participant_monitor_callback_info_s monitor_callback_info_;
    std::thread participant_monitor_thread_;
    std::atomic_bool participant_monitor_thread_flag_;
};

#endif  // _HMW_RTICONNEXTDDS_HMW_DOMAINPARTICIPANT_IMPL_HPP_