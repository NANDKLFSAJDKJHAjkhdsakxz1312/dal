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
#include <mutex>
#include <condition_variable>
#include "cyclonedds/dds/dds.h"
#include "hmw/ret_type.h"
#include "hmw/participant_monitor.h"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"

class ParticipantMonitor
{
    struct callback_info_s {
        hmw_participant_monitor_callback callback;
        void *data;
    };
private: 
    bool is_running_ = false;
    std::mutex callback_list_mutex_;
    bool callback_list_processing_ = false;
    std::vector<callback_info_s> callback_list_;
    dds_entity_t monitor_participant_ = -1;
    dds_entity_t rd_participant_ = -1;
    bool monitor_participant_exist_ = false;

    void ProcessCallback(const dds_sample_info_t &c_sample_info, const dds_builtintopic_participant_t &builtin_msg);
    void OnParticipantMonitor();
    bool Init(uint32_t domainID);
protected:
    ParticipantMonitor();
    static ParticipantMonitor *singleton_;
public:
    ParticipantMonitor(ParticipantMonitor& other) = delete;
    void operator=(ParticipantMonitor& other) = delete;
    ~ParticipantMonitor();
    static ParticipantMonitor* GetInstance();

    void RunMonitor(uint32_t domainID);
    void AddCallback(hmw_participant_monitor_callback callback, void *data);
};

#endif  // _HMW_CYCLONE_PARTICIPANT_MONITOR_HPP_