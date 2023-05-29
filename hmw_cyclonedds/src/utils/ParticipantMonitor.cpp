#include "hmw_cyclonedds/utils/ParticipantMonitor.hpp"

ParticipantMonitor::~ParticipantMonitor()
{
    monitor_callback_info_s *p = nullptr;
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

    monitor_callback_info_s *callback_info = new monitor_callback_info_s;
    *callback_info = {callback, data, dds_time()};
    this->listener_process_callback_arg_list_.emplace_back(callback_info);
    dds_listener_t *c_listener = dds_create_listener(NULL);
    dds_lset_data_available_arg(c_listener, ParticipantMonitor::ProcessCallback, callback_info, true);
    dds_entity_t builtin_reader = dds_create_reader(monitor_participant, DDS_BUILTIN_TOPIC_DCPSPARTICIPANT, NULL, c_listener);
    if (builtin_reader < 0) {
        std::cout << "Initialize builtin reader failed." << std::endl;
    }
    return;
}

void ParticipantMonitor::ProcessCallback(dds_entity_t reader, void *arg)
{
    std::cout << "Into ProcessCallback()" << std::endl;
    void *builtin_samples = nullptr;
    dds_sample_info_t builtin_infos;
    dds_builtintopic_participant_t *builtin_msg = nullptr;
    
    monitor_callback_info_s *callback_info = nullptr;
    int builtin_rc = 0;
    builtin_rc = dds_take(reader, &builtin_samples, &builtin_infos, 1, 1);
    if (builtin_rc > 0 && (builtin_infos.instance_state == DDS_IST_NOT_ALIVE_DISPOSED || builtin_infos.valid_data)) {
        builtin_msg = (dds_builtintopic_participant_t*)builtin_samples;
        callback_info = reinterpret_cast<monitor_callback_info_s*>(arg);
    }
    if (callback_info == nullptr) {
        std::cout << "Builtin reader read nothing." << std::endl;
        return;
    }
    ParticipantMonitor& pm = ParticipantMonitor::GetInstance();

    std::lock_guard<std::mutex> lkg(pm.monitor_mutex);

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
        break;
    }

    participant_born_info_s *part_info = nullptr;
    size_t part_info_len = sizeof(participant_born_info_s);
    dds_qget_userdata(builtin_msg->qos, (void**)&part_info, &part_info_len);

    if (h_info.status == HMW_PARTICIPANT_ONLINE) {
        if (part_info->born_time < callback_info->monitor_reg_time) {
            dds_free(part_info);
            dds_return_loan(reader, &builtin_samples, 1);
            return;
        }
    }

    (callback_info->callback)(&h_info, callback_info->data);

    dds_return_loan(reader, &builtin_samples, 1);
    dds_free(part_info);
    return;
}
