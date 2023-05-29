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

#ifndef _HMW_CYCLONE_PARTICIPANT_MONITOR_HPP_
#define _HMW_CYCLONE_PARTICIPANT_MONITOR_HPP_

#include <iostream>
#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
#include <unordered_map>
#include <map>
#include <set>
#include "cyclonedds/dds/dds.h"
#include "hmw/ret_type.h"
#include "hmw/guid.h"
#include "hmw/domain_participant.h"
#include "hmw/participant_monitor.h"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"

class ParticipantMonitor
{
public:
    struct monitor_callback_info_s {
        hmw_participant_monitor_callback callback = nullptr;
        void *data = nullptr;
        dds_time_t monitor_reg_time = 0;
    };

private: 
    std::vector<monitor_callback_info_s*> listener_process_callback_arg_list_;

public:
    ParticipantMonitor() = default;
    ParticipantMonitor(const ParticipantMonitor &) = delete;
    ParticipantMonitor(ParticipantMonitor &&) = delete;
    ParticipantMonitor& operator=(const ParticipantMonitor &) = delete;
    ParticipantMonitor& operator=(ParticipantMonitor &&) = delete;
    ~ParticipantMonitor();

public:
    static ParticipantMonitor& GetInstance();
    void SetMonitor(const uint32_t &domainID, dds_entity_t monitor_participant, const hmw_guid_t &ex_particiaptnt, 
                    hmw_participant_monitor_callback callback, void *data);
    std::mutex monitor_mutex;

private:
    static void ProcessCallback(dds_entity_t reader, void *arg);
};

struct participant_born_info_s {
    uint8_t monitor_flag = 0;
    dds_time_t born_time = 0;
};

#endif  // _HMW_CYCLONE_PARTICIPANT_MONITOR_HPP_