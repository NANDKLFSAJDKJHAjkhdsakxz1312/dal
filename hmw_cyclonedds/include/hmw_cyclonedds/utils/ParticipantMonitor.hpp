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
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include "cyclonedds/dds/dds.h"
#include "hmw/ret_type.h"
#include "hmw/guid.h"
#include "hmw/domain_participant.h"
#include "hmw/participant_monitor.h"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"
#include "hmw_cyclonedds/utils/DiscoveryMessage.h"



class ParticipantMonitor
{
public:
    struct hmw_guid_num_s {
        uint64_t guid_high = 0;
        uint64_t guid_low = 0;
        bool operator<(const hmw_guid_num_s &other) const {
            if (this->guid_high < other.guid_high) return true;
            if (this->guid_high > other.guid_high) return false;
            if (this->guid_low < other.guid_low) return true;
            return false;
        }
        bool operator==(const hmw_guid_num_s &other) const {
            return this->guid_high == other.guid_high && this->guid_low == other.guid_low;
        }
    };

    struct monitor_callback_info_s {
        hmw_participant_monitor_callback callback = nullptr;
        void *data = nullptr;
        dds_time_t monitor_launch_time = 0;
    };

    struct monitor_thread_info_s {
        dds_entity_t monitor_builtin_participant = -1;
        dds_entity_t monitor_builtin_reader = -1;
        dds_entity_t monitor_notify_reader = -1;
        dds_entity_t monitor_notify_writer = -1;
        uint8_t counter = 0;
    };

    struct participant_record_s {
        uint8_t guid[16] = {0};
        uint8_t launch_time[8] = {0}; 
    };

private: 
    std::mutex monitor_mutex;
    std::unordered_map<uint32_t, monitor_thread_info_s> monitor_thread_list_; // <domainID, thread_info>
    std::unordered_map<uint32_t, std::map<hmw_guid_num_s, monitor_callback_info_s>> monitor_callback_list_;
    std::set<hmw_guid_num_s> homogeneous_list_;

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

private:
    void OnParticipantMonitor(const uint32_t &domainID);    // thread loop
    void ProcessCallback(const uint32_t &domainID, const dds_sample_info_t &c_sample_info, 
                         const dds_builtintopic_participant_t *builtin_msg);
    void AddCallback(const uint32_t &domainID, const hmw_guid_num_s &guid_num, 
                     monitor_callback_info_s monitor_callbakc_info);
    void RemoveCallback(const uint32_t &domainID, const hmw_guid_num_s &guid_num);    // execute in ProcessCallback, when callback's master monitor is down.
    void TerminateMonitor(const uint32_t &domainID);    // execute in ProcessCallback, set false to status flag, when the last monitor thread is going to down.
    
    void WriteBlacklist(const uint32_t &domainID, uint8_t *guid_arr);   // write self to list by monitor created.
    bool CheckBlacklist(const uint32_t &domainID, uint8_t *guid_arr);   // check it is monitor of normal when discoverying.
    void DropBlacklist(const uint32_t &domainID, uint8_t *guid_arr);    // when other monithers is down.
    void DeleteBlacklist(const uint32_t &domainID);     // delete file when the last monitor is going to down.
    
    void UpdateDiscoveryHistory(const uint32_t &domainID, uint8_t *guid_arr);   // record the previous found by pre-monitor.
    int CheckDiscoveryHistory(const uint32_t &domainID, uint8_t *guid_arr, const dds_time_t &monitor_launch_time);    // shield the previous when a new monitor is up.
    void DropDiscoveryHistory(const uint32_t &domainID, uint8_t *guid_arr);     // drop from record when a normal one is down.
    void DeleteDiscoveryHistory(const uint32_t &domainID);   // delete file when the last monitor is going to down.
};

#endif  // _HMW_CYCLONE_PARTICIPANT_MONITOR_HPP_