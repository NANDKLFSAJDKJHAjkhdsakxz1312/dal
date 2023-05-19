#include "hmw_cyclonedds/utils/ParticipantMonitor.hpp"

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
    DiscoveryMessage_Msg notify_msg;

    if (this->monitor_thread_list_.count(domainID) == 0) {  // None monitor for this domain, create newone.
        dds_qos_t *qos = dds_create_qos();
        dds_qset_reliability(qos, DDS_RELIABILITY_BEST_EFFORT, 0);
        dds_qset_durability(qos, DDS_DURABILITY_VOLATILE);
        dds_qset_history(qos, DDS_HISTORY_KEEP_LAST, 1);
        dds_entity_t builtin_reader = dds_create_reader(monitor_participant, DDS_BUILTIN_TOPIC_DCPSPARTICIPANT, qos, NULL);
        if (builtin_reader < 0) {
            this->DeleteBlacklist(domainID);
            std::cout << "Initialize builtin reader failed." << std::endl;
            return;
        }
        this->WriteBlacklist(domainID, (uint8_t*)&h_guid);

        // std::string notify_topic_name = "monitor_notify_" + std::to_string(domainID);
        // dds_entity_t notify_topic = dds_create_topic(monitor_participant, &DiscoveryMessage_Msg_desc, notify_topic_name.c_str(), NULL, NULL);
        // dds_entity_t notify_writer = dds_create_writer(monitor_participant, notify_topic, NULL, NULL);
        // dds_entity_t notify_reader = dds_create_reader(monitor_participant, notify_topic, NULL, NULL);

        monitor_thread_info_s monitor_thread_info;
        monitor_thread_info.monitor_builtin_participant = monitor_participant;
        monitor_thread_info.monitor_builtin_reader = builtin_reader;
        // monitor_thread_info.monitor_notify_reader = notify_reader;
        // monitor_thread_info.monitor_notify_writer = notify_writer;
        monitor_thread_info.counter = 1;
        this->monitor_thread_list_[domainID] = monitor_thread_info;

        dds_time_t curr = dds_time();
        this->AddCallback(domainID, h_guid_num, {callback, data, curr});
        // std::cout << "monitor create time: " << curr << std::endl;

        // notify_msg.discovery_flag = 1;
        // memcpy(notify_msg.guid, &h_guid, GUID_SIZE);
        // dds_write(notify_writer, &notify_msg);
        // dds_write_flush(notify_writer);

        std::thread th(&ParticipantMonitor::OnParticipantMonitor, this, domainID);
        if (th.joinable()) {
            th.join();
        }
    }
   
    else {  // A monitor for this domain is existed.
        this->WriteBlacklist(domainID, (uint8_t*)&h_guid);
        this->monitor_thread_list_[domainID].counter++;
        dds_time_t curr = dds_time();
        this->AddCallback(domainID, h_guid_num, {callback, data, curr});
        // dds_write(notify_writer, &notify_msg);
        // dds_write_flush(notify_writer);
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

    uint8_t *part_data = nullptr;
    size_t part_data_len = 1;
    if (dds_qget_userdata(builtin_msg->qos, (void**)&part_data, &part_data_len) && part_data) {
        if (*part_data == 1) {
            dds_free(part_data); 
            part_data = nullptr;
            this->homogeneous_list_.emplace(guid_num);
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
        if (this->CheckBlacklist(domainID, (uint8_t*)&h_info.guid)) {
            return;
        }
        // std::cout << "builtin_infos->normal online time: " << c_sample_info.source_timestamp << std::endl;
        break;
    default:
        h_info.status = HMW_PARTICIPANT_OFFLINE_ABNORMALLY;
        if (this->monitor_callback_list_[domainID].count(guid_num) != 0) {
            this->monitor_thread_list_[domainID].counter--;
            this->RemoveCallback(domainID, guid_num);
            if (this->monitor_thread_list_[domainID].counter == 0) {
                this->TerminateMonitor(domainID);
            }
            this->DropBlacklist(domainID, (uint8_t*)&h_info.guid);
            return;
        }
        this->DropDiscoveryHistory(domainID, (uint8_t*)&h_info.guid);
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
            // std::cout << "builtin_infos->discovery time: " << builtin_infos.source_timestamp << std::endl;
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

void ParticipantMonitor::WriteBlacklist(const uint32_t &domainID, uint8_t*guid_arr)
{
    DIR *dir = nullptr;
    dir = opendir("/home/.cyclone_monitor");
    if (!dir) {
        mkdir("/home/.cyclone_monitor", 0777);
    }
    else {
        closedir(dir);
    }
    dds_time_t curr = dds_time();
    participant_record_s monitor_record;
    memcpy(monitor_record.guid, guid_arr, GUID_SIZE);
    memcpy(monitor_record.launch_time, &curr, sizeof(dds_time_t));
    
    std::string monitor_file_path = "/home/.cyclone_monitor/monitor_blacklist_" + std::to_string(domainID);
    FILE* fd = nullptr;
    if (access(monitor_file_path.c_str(), F_OK) != 0) {
        fd = fopen(monitor_file_path.c_str(), "wb");
        if (fd == nullptr) {
            return;
        }
    }
    else {
        fd = fopen(monitor_file_path.c_str(), "ab");
    }

    flockfile(fd);
    fseek(fd, 0, SEEK_END);
    fwrite(&monitor_record, sizeof(participant_record_s), 1, fd);
    fflush(fd);
    funlockfile(fd);
    fclose(fd);
    return;
}

bool ParticipantMonitor::CheckBlacklist(const uint32_t &domainID, uint8_t *guid_arr)
{
    std::string monitor_file_path = "/home/.cyclone_monitor/monitor_blacklist_" + std::to_string(domainID);
    participant_record_s monitor_record;

    FILE* fd = fopen(monitor_file_path.c_str(), "rb");   
    flockfile(fd);
    while (!feof(fd)) {
        fread(&monitor_record, sizeof(participant_record_s), 1, fd);
        if (memcmp(monitor_record.guid, guid_arr, GUID_SIZE) == 0) {
            funlockfile(fd);
            return true;
        }
        memset(&monitor_record, 0, sizeof(participant_record_s));
    }
    funlockfile(fd);
    fclose(fd);
    return false;
}

void ParticipantMonitor::DropBlacklist(const uint32_t &domainID, uint8_t *guid_arr)
{
    std::string monitor_file_path = "/home/.cyclone_monitor/monitor_blacklist_" + std::to_string(domainID);
    std::vector<std::vector<uint8_t>> list;
    participant_record_s monitor_record;
    bool find_flag = false;

    FILE* fd = fopen(monitor_file_path.c_str(), "rb+");
    if (!fd) {
        return;
    }
    flockfile(fd);
    while (!feof(fd)) {
        fread(&monitor_record, sizeof(participant_record_s), 1, fd);
        if (!find_flag && memcmp(monitor_record.guid, guid_arr, GUID_SIZE) == 0) {
            find_flag = true;
            continue;
        }
        list.emplace_back(std::vector<uint8_t>(monitor_record.guid, monitor_record.guid + GUID_SIZE));
    }
    truncate(monitor_file_path.c_str(), 0);
    for (const auto &guid_item : list) {
        fseek(fd, 0, SEEK_SET);
        fwrite(guid_item.data(), sizeof(participant_record_s), 1, fd);
    }
    fflush(fd);
    funlockfile(fd);
    fclose(fd);
    return;
}

void ParticipantMonitor::DeleteBlacklist(const uint32_t &domainID)
{
    std::string monitor_file_path = "/home/.cyclone_monitor/monitor_blacklist_" + std::to_string(domainID);
    remove(monitor_file_path.c_str());
}

void ParticipantMonitor::UpdateDiscoveryHistory(const uint32_t &domainID, uint8_t *guid_arr)
{
    DIR *dir = nullptr;
    dir = opendir("/home/.cyclone_monitor");
    if (!dir) {
        mkdir("/home/.cyclone_monitor", 0777);
    }
    else {
        closedir(dir);
    }

    participant_record_s normal_prt;
    dds_time_t curr = dds_time();
    memcpy(normal_prt.launch_time, &curr, sizeof(dds_time_t));
    memcpy(normal_prt.guid, &guid_arr, GUID_SIZE);

    std::string monitor_file_path = "/home/.cyclone_monitor/monitor_discovery_history_" + std::to_string(domainID);
    FILE* fd = nullptr;
    if (access(monitor_file_path.c_str(), F_OK) != 0) {
        fd = fopen(monitor_file_path.c_str(), "wb");
        if (fd == nullptr) {
            return;
        }
    }
    else {
        fd = fopen(monitor_file_path.c_str(), "ab");
    }

    flockfile(fd);
    fseek(fd, 0, SEEK_END);
    fwrite(&normal_prt, sizeof(participant_record_s), 1, fd);
    fflush(fd);
    funlockfile(fd);
    fclose(fd);
    return;
}

int ParticipantMonitor::CheckDiscoveryHistory(const uint32_t &domainID, uint8_t *guid_arr, const dds_time_t &monitor_launch_time)
{
    std::string monitor_file_path = "/home/.cyclone_monitor/monitor_discovery_history_" + std::to_string(domainID);

    FILE* fd = nullptr;
    fd = fopen(monitor_file_path.c_str(), "rb");  
    if (!fd) {
        return false;
    }

    flockfile(fd);
    participant_record_s normal_prt;
    dds_time_t normal_launch_time = 0;
    fseek(fd, 0, SEEK_SET);
    while (!feof(fd)) {
        fread(&normal_prt, sizeof(participant_record_s), 1, fd);
        memcpy(&normal_launch_time, normal_prt.launch_time, sizeof(dds_time_t));
        std::cout << "time stamp: " << normal_launch_time << " | " << monitor_launch_time << std::endl;
        if (memcmp(normal_prt.guid, guid_arr, GUID_SIZE) == 0) {
            std::cout << "find history record." << std::endl;
            if (normal_launch_time > monitor_launch_time) {  
                funlockfile(fd);
                return 1;   // new but not out-of-date 
            }
            funlockfile(fd);
            return -1;  // out-of-date 
        }
        memset(&normal_prt, 0, sizeof(participant_record_s));
        normal_launch_time = 0;
    }
    funlockfile(fd);
    fclose(fd);
    return 0;   // new
}

void ParticipantMonitor::DropDiscoveryHistory(const uint32_t &domainID, uint8_t *guid_arr)
{
    std::string monitor_file_path = "/home/.cyclone_monitor/monitor_discovery_history_" + std::to_string(domainID);
    std::vector<std::vector<uint8_t>> list;
    bool find_flag = false;

    FILE* fd = fopen(monitor_file_path.c_str(), "rb+");
    if (!fd) {
        return;
    }
    flockfile(fd);
    participant_record_s normal_prt;
    while (!feof(fd)) {
        fread(&normal_prt, sizeof(participant_record_s), 1, fd);
        if (!find_flag && memcmp(normal_prt.guid, guid_arr, GUID_SIZE) == 0) {
            find_flag = true;
            continue;
        }
        list.emplace_back(std::vector<uint8_t>(normal_prt.guid, normal_prt.guid + GUID_SIZE));
    }
    truncate(monitor_file_path.c_str(), 0);
    for (const auto &guid_item : list) {
        fseek(fd, 0, SEEK_END);
        fwrite(guid_item.data(), 16, 1, fd);
    }
    fflush(fd);
    funlockfile(fd);
    fclose(fd);
    return;
}

void ParticipantMonitor::DeleteDiscoveryHistory(const uint32_t &domainID)
{
    std::string monitor_file_path = "/home/.cyclone_monitor/monitor_discovery_history_" + std::to_string(domainID);
    remove(monitor_file_path.c_str());
}