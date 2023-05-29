#include "hmw_cyclonedds/utils/ParticipantMonitor.hpp"

ParticipantMonitor::~ParticipantMonitor()
{
    process_callback_arg_s *p = nullptr;
    for (int i = 0; i < this->listener_process_callback_arg_list_.size(); i++) {
        p = this->listener_process_callback_arg_list_[i];
        delete p;
        p = nullptr;
        this->listener_process_callback_arg_list_[i] = nullptr;
    }
    this->listener_process_callback_arg_list_.clear();
}

ParticipantMonitor& ParticipantMonitor::GetInstance()
{
    static ParticipantMonitor singleton_;
    return singleton_;
}

void ParticipantMonitor::SetMonitor(const uint32_t &domainID, dds_entity_t monitor_participant, const hmw_guid_t &h_guid,
                                    hmw_participant_monitor_callback callback, void *data)
{
    std::cout <<"Into SetMonitor()" << std::endl;
    hmw_guid_num_s h_guid_num;
    memcpy((uint8_t*)&h_guid_num, (const uint8_t*)&h_guid, GUID_SIZE);

    dds_time_t curr = dds_time();
    this->AddCallback(domainID, h_guid_num, {callback, data, curr});

    dds_listener_t *c_listener = dds_create_listener(NULL);
    process_callback_arg_s *process_arg = new process_callback_arg_s;
    *process_arg = {domainID, h_guid_num};
    this->listener_process_callback_arg_list_.emplace_back(process_arg);
    dds_lset_data_available_arg(c_listener, ParticipantMonitor::ProcessCallback, process_arg, true);
    dds_entity_t builtin_reader = dds_create_reader(monitor_participant, DDS_BUILTIN_TOPIC_DCPSPARTICIPANT, NULL, c_listener);
    if (builtin_reader < 0) {
        std::cout << "Initialize builtin reader failed." << std::endl;
    }
    return;
}

void ParticipantMonitor::AddCallback(const uint32_t &domainID, const hmw_guid_num_s &guid_num,
                                     monitor_callback_info_s monitor_callbakc_info)
{
    std::lock_guard<std::mutex> lkg(this->monitor_mutex);
    std::map<hmw_guid_num_s, monitor_callback_info_s> monitor_callback_item;
    monitor_callback_item.try_emplace(guid_num, monitor_callbakc_info);
    this->monitor_callback_list_.try_emplace(domainID, monitor_callback_item);
}

ParticipantMonitor::monitor_callback_info_s ParticipantMonitor::FetchCallback(const uint32_t &domainID, const hmw_guid_num_s& guid_num)
{
    if (this->monitor_callback_list_.count(domainID) && this->monitor_callback_list_[domainID].count(guid_num)) {
        return this->monitor_callback_list_[domainID][guid_num];
    }
    return {nullptr, nullptr, 0};
}

void ParticipantMonitor::ProcessCallback(dds_entity_t reader, void *arg)
{
    std::cout << "Into ProcessCallback()" << std::endl;
    void *builtin_samples = nullptr;
    dds_sample_info_t builtin_infos;
    dds_builtintopic_participant_t *builtin_msg = nullptr;
    
    process_callback_arg_s *process_arg = nullptr;
    int builtin_rc = 0;
    builtin_rc = dds_take(reader, &builtin_samples, &builtin_infos, 1, 1);
    if (builtin_rc > 0 && (builtin_infos.instance_state == DDS_IST_NOT_ALIVE_DISPOSED || builtin_infos.valid_data)) {
        builtin_msg = (dds_builtintopic_participant_t*)builtin_samples;
        process_arg = reinterpret_cast<process_callback_arg_s*>(arg);
    }
    if (process_arg == nullptr) {
        std::cout << "Builtin reader read nothing." << std::endl;
        return;
    }
    ParticipantMonitor& pm = ParticipantMonitor::GetInstance();
    uint32_t domainID = process_arg->domain_id;
    monitor_callback_info_s callback_info = pm.FetchCallback(process_arg->domain_id, process_arg->guid_bum);


    std::lock_guard<std::mutex> lkg(pm.monitor_mutex);

    hmw_guid_num_s guid_num;
    memcpy((uint8_t*)&guid_num, builtin_msg->key.v, GUID_SIZE);
    if (pm.homogeneous_list_.count(guid_num) != 0) {
        pm.homogeneous_list_.erase(guid_num);
        return;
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

    switch (builtin_infos.instance_state) {
    case DDS_IST_ALIVE:
        h_info.status = HMW_PARTICIPANT_ONLINE;
        break;
    default:
        h_info.status = HMW_PARTICIPANT_OFFLINE_ABNORMALLY;
        if (pm.monitor_callback_list_[domainID].count(guid_num) != 0) {
            pm.RemoveCallback(domainID, guid_num);
        }
        break;
    }

    participant_born_info_s *part_info = nullptr;
    size_t part_info_len = sizeof(participant_born_info_s);
    dds_qget_userdata(builtin_msg->qos, (void**)&part_info, &part_info_len);

    std::cout << "ProcessCallback(): " << part_info->born_time << " | " 
              << pm.monitor_callback_list_[domainID][process_arg->guid_bum].monitor_launch_time << std::endl;
    if (h_info.status == HMW_PARTICIPANT_ONLINE) {
        if (part_info->born_time < pm.monitor_callback_list_[domainID][process_arg->guid_bum].monitor_launch_time) {
            dds_free(part_info);
            dds_return_loan(reader, &builtin_samples, 1);
            return;
        }
    }

    (callback_info.callback)(&h_info, callback_info.data);

    dds_return_loan(reader, &builtin_samples, 1);
    dds_free(part_info);
    return;
}

void ParticipantMonitor::RemoveCallback(const uint32_t &domainID, const hmw_guid_num_s &guid_num)
{
    this->monitor_callback_list_[domainID].erase(guid_num);
    return;
}
