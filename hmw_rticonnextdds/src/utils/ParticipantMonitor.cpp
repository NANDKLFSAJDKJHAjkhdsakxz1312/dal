#include "hmw_rticonnextdds/utils/ParticipantMonitor.hpp"

ParticipantMonitor::~ParticipantMonitor()
{
    std::cout << "~ParticipantMonitor()" << std::endl;
}

ParticipantMonitor& ParticipantMonitor::GetInstance()
{
    static ParticipantMonitor singleton_;
    return singleton_;
}

void ParticipantMonitor::SetMonitor(const uint32_t &domainID, dds_entity_t monitor_participant, const hmw_guid_t &h_guid, 
                                    hmw_participant_monitor_callback callback, void *data)
{
    hmw_guid_num_s h_guid_num;
    memcpy((uint8_t*)&h_guid_num, (const uint8_t*)&h_guid, GUID_SIZE);

    if (this->monitor_thread_list_.count(domainID) == 0) {  // None monitor for this domain, create newone.
        dds_qos_t *qos = dds_create_qos();
        dds_qset_reliability(qos, DDS_RELIABILITY_BEST_EFFORT, 0);
        dds_qset_durability(qos, DDS_DURABILITY_VOLATILE);
        dds_qset_history(qos, DDS_HISTORY_KEEP_LAST, 1);
        dds_entity_t builtin_reader = dds_create_reader(monitor_participant, DDS_BUILTIN_TOPIC_DCPSPARTICIPANT, qos, NULL);
        if (builtin_reader < 0) {
            std::cout << "Initialize builtin reader failed." << std::endl;
            return;
        }

        monitor_thread_info_s monitor_thread_info;
        monitor_thread_info.monitor_builtin_participant = monitor_participant;
        monitor_thread_info.monitor_builtin_reader = builtin_reader;
        monitor_thread_info.counter = 1;
        this->monitor_thread_list_[domainID] = monitor_thread_info;

        dds_time_t curr = dds_time();
        this->AddCallback(domainID, h_guid_num, {callback, data, curr});

        std::thread th(&ParticipantMonitor::OnParticipantMonitor, this, domainID);
        if (th.joinable()) {
            th.join();
        }
    }
   
    else {  // A monitor for this domain is existed.
        this->monitor_thread_list_[domainID].counter++;
        dds_time_t curr = dds_time();
        this->AddCallback(domainID, h_guid_num, {callback, data, curr});
    }
    return;
}

void ParticipantMonitor::AddCallback(const uint32_t &domainID, const hmw_guid_num_s &guid_num, 
                                     monitor_callback_info_s monitor_callbakc_info)
{
    std::lock_guard<std::mutex> lkg(this->monitor_mutex);
    std::map<hmw_guid_num_s, monitor_callback_info_s> monitor_callback_item;
    monitor_callback_item.emplace(guid_num, monitor_callbakc_info);
    this->monitor_callback_list_.emplace(domainID, monitor_callback_item);
}

void ParticipantMonitor::ProcessCallback(const uint32_t &domainID, const dds_sample_info_t &c_sample_info, 
                                         const dds_builtintopic_participant_t *builtin_msg)
{
    std::lock_guard<std::mutex> lkg(this->monitor_mutex);

    hmw_guid_num_s guid_num;
    memcpy((uint8_t*)&guid_num, builtin_msg->key.v, GUID_SIZE);
    if (this->homogeneous_list_.count(guid_num) != 0) {
        this->homogeneous_list_.erase(guid_num);
        return;
    }

    participant_born_info_s *part_info = nullptr;
    size_t part_info_len = sizeof(participant_born_info_s);
    if (dds_qget_userdata(builtin_msg->qos, (void**)&part_info, &part_info_len) && part_info) {
        if (part_info->monitor_flag == 1) {
            this->homogeneous_list_.emplace(guid_num);
            dds_free(part_info); 
            part_info = nullptr;
            return;
        };
    }

    hmw_participant_monitor_info_t h_info;
    h_info.participant_name.str = NULL;
    h_info.participant_name.length = 0;

    char *entity_name = NULL;
    if (dds_qget_entity_name(builtin_msg->qos, &entity_name)) {
        h_info.participant_name.str = entity_name;
        h_info.participant_name.length = strlen(h_info.participant_name.str);
    }

    memcpy((uint8_t*)&h_info.guid, builtin_msg->key.v, GUID_SIZE);

    switch (c_sample_info.instance_state) {
    case DDS_IST_ALIVE:
        h_info.status = HMW_PARTICIPANT_ONLINE;
        break;
    default:
        h_info.status = HMW_PARTICIPANT_OFFLINE_ABNORMALLY;
        if (this->monitor_callback_list_[domainID].count(guid_num) != 0) {
            this->monitor_thread_list_[domainID].counter--;
            this->RemoveCallback(domainID, guid_num);
            if (this->monitor_thread_list_[domainID].counter == 0) {
                this->TerminateMonitor(domainID);
            }
            return;
        }
        break;
    }

    std::map<hmw_guid_num_s, monitor_callback_info_s> *callback_list = &(this->monitor_callback_list_[domainID]);
    std::map<hmw_guid_num_s, monitor_callback_info_s>::iterator it;

    int type = 0;
    if (h_info.status == HMW_PARTICIPANT_ONLINE) {
        for (it = callback_list->begin(); it != callback_list->end(); it++) {
            if (c_sample_info.source_timestamp < this->monitor_callback_list_[domainID][it->first].monitor_launch_time) {
                continue;
            }
            ((it->second).callback)(&h_info, (it->second).data);      
        }
        dds_free(part_info);
        part_info = nullptr;
        return;
    }

    for (it = callback_list->begin(); it != callback_list->end(); it++) {
        ((it->second).callback)(&h_info, (it->second).data);
    }
    return;
}

void ParticipantMonitor::OnParticipantMonitor(const uint32_t &domainID)
{
    dds_entity_t builtin_reader = this->monitor_thread_list_[domainID].monitor_builtin_reader;
    void *builtin_samples = nullptr;
    dds_sample_info_t builtin_infos;
    dds_builtintopic_participant_t *builtin_msg = nullptr;
    
    int builtin_rc = 0;
    while (this->monitor_thread_list_[domainID].counter) {
        builtin_rc = dds_take(builtin_reader, &builtin_samples, &builtin_infos, 1, 1);
        if (builtin_rc > 0 && (builtin_infos.instance_state == DDS_IST_NOT_ALIVE_DISPOSED || builtin_infos.valid_data)) {
            builtin_msg = (dds_builtintopic_participant_t*)builtin_samples;
            this->ProcessCallback(domainID, builtin_infos, builtin_msg);
        }
        dds_return_loan(builtin_reader, &builtin_samples, 1);
        dds_sleepfor(DDS_MSECS (10));
    }
    return;
}

void ParticipantMonitor::RemoveCallback(const uint32_t &domainID, const hmw_guid_num_s &guid_num)
{
    this->monitor_callback_list_[domainID].erase(guid_num);
    return;
}

void ParticipantMonitor::TerminateMonitor(const uint32_t &domainID)
{
    dds_delete(this->monitor_thread_list_[domainID].monitor_builtin_participant);
}
