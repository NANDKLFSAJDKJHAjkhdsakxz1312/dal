#include "hmw_cyclonedds/utils/ParticipantMonitor.hpp"

ParticipantMonitor::ParticipantMonitor() { }

ParticipantMonitor::~ParticipantMonitor() { }

ParticipantMonitor* ParticipantMonitor::singleton_ = nullptr;

ParticipantMonitor* ParticipantMonitor::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new ParticipantMonitor();
    }
    return singleton_;
}

void ParticipantMonitor::SetMonitor(const uint32_t &domainID, const hmw_guid_t &h_guid, 
                                    hmw_participant_monitor_callback callback, void *data)
{
    hmw_guid_num_s h_guid_num;
    memcpy((uint8_t *)&h_guid_num, (const uint8_t *)&h_guid, GUID_SIZE);

    if (this->monitor_thread_list_.count(domainID) == 0) {  // None monitor for this domain, create newone.
        dds_entity_t monitor_participant = dds_create_participant(domainID, NULL, NULL);
        if (monitor_participant < 0) {
            std::cout << "Initialize builtin participant as monitor failed." << std::endl;
            return;
        }
        
        dds_entity_t builtin_reader = dds_create_reader(monitor_participant, DDS_BUILTIN_TOPIC_DCPSPARTICIPANT, NULL, NULL);
        if (builtin_reader < 0) {
            dds_delete(monitor_participant);
            std::cout << "Initialize builtin reader failed." << std::endl;
            return;
        }

        monitor_thread_info_s monitor_thread_info;
        monitor_thread_info.builtin_monitor_participant = monitor_participant;
        monitor_thread_info.builtin_monitor_reader = builtin_reader;
        monitor_thread_info.ex_monitor_participant_guids.insert(h_guid_num);
        monitor_thread_info.running_flag = false;
        monitor_thread_info.counter++;
        this->monitor_thread_list_[domainID] = monitor_thread_info;

        this->AddCallback(domainID, {h_guid_num, callback, data});
        
        std::thread th(&ParticipantMonitor::OnParticipantMonitor, this, domainID);
        if (th.joinable()) {
            th.join();
        }
    }
    else {  // A monitor for this domain is existed.
        this->monitor_thread_list_[domainID].counter++;
        this->AddCallback(domainID, {h_guid_num, callback, data});
    }

    return;
}

void ParticipantMonitor::AddCallback(const uint32_t &domainID, monitor_callback_info_s monitor_callbakc_info)
{
    std::mutex callback_list_mutex_;
    while (this->monitor_thread_list_[domainID].running_flag) std::this_thread::yield();
    std::lock_guard<std::mutex> ulk(callback_list_mutex_);

    this->monitor_thread_list_[domainID].monitor_callbacks.emplace_back(monitor_callbakc_info);
}

void ParticipantMonitor::ProcessCallback(const uint32_t &domainID, const dds_sample_info_t &c_sample_info, 
                                         const dds_builtintopic_participant_t &builtin_msg)
{
    std::mutex callback_list_mutex;
    std::lock_guard<std::mutex> ulk(callback_list_mutex);

    hmw_participant_monitor_info_t h_info;

    switch (c_sample_info.instance_state) {
    case DDS_IST_ALIVE:
        h_info.status = HMW_PARTICIPANT_ONLINE;
        break;
    default:
        h_info.status = HMW_PARTICIPANT_OFFLINE_ABNORMALLY;
        break;
    }

    char *entity_name = NULL;
    h_info.participant_name.str = NULL;
    h_info.participant_name.length = 0;
    if (dds_qget_entity_name(builtin_msg.qos, &entity_name)) {
        h_info.participant_name.str = entity_name;
        h_info.participant_name.length = strlen(h_info.participant_name.str);
    }

    memcpy((uint8_t*)&h_info.guid, builtin_msg.key.v, GUID_SIZE);

    hmw_guid_num_s guid_num;
    memcpy((uint8_t*)&guid_num, (const uint8_t*)&h_info.guid, GUID_SIZE);
    
    if (h_info.status == HMW_PARTICIPANT_OFFLINE_ABNORMALLY && this->monitor_thread_list_[domainID].ex_monitor_participant_guids.count(guid_num) != 0) {
        this->monitor_thread_list_[domainID].counter--;
        this->RemoveCallback(domainID, h_info.guid);
        if (this->monitor_thread_list_[domainID].counter == 1 && this->monitor_thread_list_[domainID].running_flag) {
            this->TerminateMonitor(domainID);
        }
    }

    std::vector<monitor_callback_info_s> *callback_list = &(this->monitor_thread_list_[domainID].monitor_callbacks);

    for (int i = 0; i < callback_list->size(); i++) {
        ((*callback_list)[i].callback)(&h_info, (*callback_list)[i].data);
    }
}

void ParticipantMonitor::OnParticipantMonitor(const uint32_t &domainID)
{
    void *builtin_samples = NULL;
    dds_sample_info_t builtin_infos;
    int builtin_rc;
    dds_builtintopic_participant_t *builtin_msg = nullptr;
    dds_entity_t builtin_reader = this->monitor_thread_list_[domainID].builtin_monitor_reader;

    this->monitor_thread_list_[domainID].running_flag = true;
    while (this->monitor_thread_list_[domainID].running_flag) {
        builtin_rc = dds_take(builtin_reader, &builtin_samples, &builtin_infos, 1, 1);
        if (builtin_rc > 0) {
            if (builtin_infos.instance_state == DDS_IST_NOT_ALIVE_DISPOSED || builtin_infos.valid_data) {
                builtin_msg = (dds_builtintopic_participant_t*)builtin_samples;
                this->ProcessCallback(domainID, builtin_infos, *builtin_msg);
            }
        }
        dds_return_loan(builtin_reader, &builtin_samples, 1);
        dds_sleepfor(DDS_MSECS (10));
    }
    return;
}

void ParticipantMonitor::RemoveCallback(const uint32_t &domainID, const hmw_guid_t &h_guid)
{
    std::vector<monitor_callback_info_s> *callback_list = &(this->monitor_thread_list_[domainID].monitor_callbacks);
    std::vector<monitor_callback_info_s>::iterator it;
    hmw_guid_num_s h_guid_num;
    memcpy((uint8_t *)&h_guid_num, (const uint8_t *)&h_guid, GUID_SIZE);
    for (it = callback_list->begin(); it != callback_list->end(); it++) {
        if (it->ex_monitor_participant_guid == h_guid_num) {
            callback_list->erase(it);
            break;
        }
    }
    return;
}

void ParticipantMonitor::TerminateMonitor(const uint32_t &domainID)
{
    this->monitor_thread_list_[domainID].running_flag = false;
    dds_delete(this->monitor_thread_list_[domainID].builtin_monitor_participant);
}