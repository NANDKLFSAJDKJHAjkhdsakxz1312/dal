#include "hmw_cyclonedds/utils/ParticipantMonitor.hpp"

void ParticipantMonitor::OnParticipantMonitor()
{
    std::cout << "monitor is running..." << std::endl;
    void *builtin_samples = NULL;
    dds_sample_info_t builtin_infos;

    int builtin_rc;
    dds_builtintopic_participant_t *builtin_msg = nullptr;
    while (true) {
        builtin_rc = dds_take(this->rd_participant_, &builtin_samples, &builtin_infos, 1, 1);
        if (builtin_rc == 1) {
            if (builtin_infos.instance_state == DDS_IST_NOT_ALIVE_DISPOSED 
                                                || builtin_infos.valid_data) {
                builtin_msg = (dds_builtintopic_participant_t*)builtin_samples;
                this->ProcessCallback(builtin_infos, *builtin_msg);
            }
            dds_return_loan (this->rd_participant_, &builtin_samples, 1);
        }
        dds_sleepfor (DDS_MSECS (10));
    }
    this->is_running_ = false;
    return;
}

ParticipantMonitor::ParticipantMonitor() { }

ParticipantMonitor::~ParticipantMonitor()
{
    if (this->monitor_participant_exist_) {
        dds_delete(this->monitor_participant_);
    }
    this->monitor_participant_exist_ = false;
    this->rd_participant_ = false;
}

ParticipantMonitor* ParticipantMonitor::singleton_ = nullptr;

ParticipantMonitor* ParticipantMonitor::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new ParticipantMonitor();
    }
    return singleton_;
}

bool ParticipantMonitor::Init()
{
    if (!this->monitor_participant_exist_) {
        this->monitor_participant_ = dds_create_participant(DDS_DOMAIN_DEFAULT, NULL, NULL);
        if (this->monitor_participant_ < 0) {
            return false;
        }
    }
    this->monitor_participant_exist_ = true;
    if (!this->rd_participant_exist_) {
        this->rd_participant_ = dds_create_reader(this->monitor_participant_, DDS_BUILTIN_TOPIC_DCPSPARTICIPANT, NULL, NULL);
        if (this->rd_participant_ < 0) {
            dds_delete(this->monitor_participant_);
            return false;
        }
    }
    this->rd_participant_exist_ = true;
    return true;
}

void ParticipantMonitor::ProcessCallback(const dds_sample_info_t &c_sample_info, const dds_builtintopic_participant_t &builtin_msg)
{
    callback_list_processing_ = true;
    std::lock_guard<std::mutex> ulk(callback_list_mutex_);
    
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

    for (int i = 0; i < callback_list_.size(); i++) {
        (callback_list_[i].callback)(&h_info, callback_list_[i].data);
    }

    callback_list_processing_ = false;
}

void ParticipantMonitor::RunMonitor()
{
    if (!Init()) {
        std::cout << "Initialize builtin participant and rd_participant failed." << std::endl;
        return;
    }
    if (!is_running_) {
        this->is_running_ = true;
        std::thread(&ParticipantMonitor::OnParticipantMonitor, this).join();
    }
}

void ParticipantMonitor::AddCallback(hmw_participant_monitor_callback callback, void *data)
{
    while (callback_list_processing_) std::this_thread::yield();
    callback_list_processing_ = false;
    std::lock_guard<std::mutex> ulk(callback_list_mutex_);
    callback_info_s cb = {callback, data};
    callback_list_.push_back(cb);
}