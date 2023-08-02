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

#ifndef _HMW_RTI_PARTICIPANT_MONITOR_HPP_
#define _HMW_RTI_PARTICIPANT_MONITOR_HPP_

#include <iostream>
#include <atomic>
#include <set>
#include <thread>
#include <chrono>
#include <string>
// #include "ndds/ndds_cpp.h"
#include "ndds/ndds_c.h"
#include "hmw/ret_type.h"
#include "hmw/guid.h"
#include "hmw/domain_participant.h"
#include "hmw/participant_monitor.h"
#include "hmw_rticonnextdds/converter/GuidConverter.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDomainParticipantImpl.hpp"

struct rti_participant_guid_num_s {
    uint64_t first_half = 0;
    uint64_t second_half = 0;
    void copy_from_rti(DDS_InstanceHandle_t &r_ins) {
        memcpy(&this->first_half, r_ins.keyHash.value, 8);
        memcpy(&this->second_half, r_ins.keyHash.value + 8, 8);
    }
    bool operator<(const rti_participant_guid_num_s &x) const {
        if (first_half < x.first_half) return true;
        if (first_half > x.first_half) return false;
        return second_half < x.second_half;
    }
};

struct rti_participant_discovery_info_s {
    uint32_t born_time = 0;
    uint32_t meta = 0;  // 0 normal, 1 monitor.
};

uint32_t rti_monitor_timestamp();

void rti_participant_monitor(HmwDomainParticipantImpl *h_participant_impl);

#endif  // _HMW_RTI_PARTICIPANT_MONITOR_HPP_