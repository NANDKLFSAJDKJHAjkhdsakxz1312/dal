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
<<<<<<< HEAD
#include <mutex>
#include <condition_variable>
#include "cyclonedds/dds/dds.h"
#include "hmw/ret_type.h"
=======
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <unordered_map>
#include <set>
#include "cyclonedds/dds/dds.h"
#include "hmw/ret_type.h"
#include "hmw/guid.h"
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
#include "hmw/participant_monitor.h"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"

class ParticipantMonitor
{
<<<<<<< HEAD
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
=======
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
        hmw_guid_num_s ex_monitor_participant_guid = {0};
        hmw_participant_monitor_callback callback = nullptr;
        void *data = nullptr;
    };
    
    struct monitor_thread_info_s {
        dds_entity_t builtin_monitor_participant = -1;
        dds_entity_t builtin_monitor_reader = -1;
        uint32_t counter = 0;
        bool running_flag = false;
        std::set<hmw_guid_num_s> ex_monitor_participant_guids;
        std::vector<monitor_callback_info_s> monitor_callbacks;
    };

private: 
    std::unordered_map<uint32_t, monitor_thread_info_s> monitor_thread_list_; // <domainID, thread_info>

protected:
    ParticipantMonitor();
    static ParticipantMonitor *singleton_;

>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
public:
    ParticipantMonitor(ParticipantMonitor& other) = delete;
    void operator=(ParticipantMonitor& other) = delete;
    ~ParticipantMonitor();
    static ParticipantMonitor* GetInstance();

<<<<<<< HEAD
    void RunMonitor(uint32_t domainID);
    void AddCallback(hmw_participant_monitor_callback callback, void *data);
=======
    void SetMonitor(const uint32_t &domainID, const hmw_guid_t &ex_particiaptnt, 
                    hmw_participant_monitor_callback callback, void *data);

private:
    void ProcessCallback(const uint32_t &domainID, const dds_sample_info_t &c_sample_info, 
                         const dds_builtintopic_participant_t &builtin_msg);
    void OnParticipantMonitor(const uint32_t &domainID);
    void AddCallback(const uint32_t &domainID, monitor_callback_info_s monitor_callbakc_info);
    void RemoveCallback(const uint32_t &domainID, const hmw_guid_t &h_guid);   // execute in ProcessCallback
    void TerminateMonitor(const uint32_t &domainID);    // execute in ProcessCallback
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
};

#endif  // _HMW_CYCLONE_PARTICIPANT_MONITOR_HPP_