#include "hmw_rticonnextdds/utils/ParticipantMonitor.hpp"

using namespace std::chrono_literals;

static void print_guid_num(rti_participant_guid_num_s guid_num)
{
    for (int i = 0; i < 8; i++) {
        printf("%x", *((uint8_t *)&guid_num.first_half + i));
    }
    for (int i = 0; i < 8; i++) {
        printf("%x", *((uint8_t *)&guid_num.second_half + i));
    }
    printf("\n");
}

static void print_ins_handle(DDS_InstanceHandle_t ins_handle)
{
    for (int i = 0; i < 16; i++) {
        printf("%x", *((uint8_t *)ins_handle.keyHash.value + i));
    }
    printf("\n");
}

static bool retreval_handle_seq(int index, const DDS_InstanceHandleSeq &ins_seq, 
    rti_participant_guid_num_s &guid_num, DDS_InstanceHandle_t &ins_handle)
{
    if (index < 0 || index >= ins_seq._length) return false;
    DDS_InstanceHandle_t *ins = ins_seq.get_contiguous_buffer() + index * 16;
    ins_handle = ins_seq.get_at(index);
    guid_num.copy_from_rti(ins_handle);
    return true;
}

uint32_t rti_monitor_timestamp()
{
    int64_t nanosec = std::chrono::system_clock::now().time_since_epoch().count();
    int64_t millsec = nanosec / 1000000;
    return millsec & 0xFFFFFFFF;
}

void rti_participant_monitor(HmwDomainParticipantImpl *h_participant_impl)
{
    if (!(h_participant_impl && h_participant_impl->RtiddsDomainParticipant())) return;
    uint32_t monitor_born_timestamp = rti_monitor_timestamp();

    DDSDomainParticipant *local_participant = 
        h_participant_impl->RtiddsDomainParticipant();
    hmw_participant_monitor_callback monitor_callback 
        = h_participant_impl->get_monitor_callback();
    void *monitor_callback_data = h_participant_impl->get_monitor_callback_data();

    std::set<rti_participant_guid_num_s> discoveried_part_list;
    std::set<rti_participant_guid_num_s> latest_discoveried_part_list;
    std::set<rti_participant_guid_num_s>::iterator it;
    rti_participant_discovery_info_s *discovery_info = nullptr;
    DDS_ReturnCode_t ret = DDS_RETCODE_ERROR;
    hmw_participant_monitor_info_s *h_info = new hmw_participant_monitor_info_s;

    while (h_participant_impl->get_participant_monitor_flag().load()) {
        DDS_InstanceHandleSeq ins_seq;
        DDS_InstanceHandle_t ins_handle;
        rti_participant_guid_num_s guid_num;
        DDS_ParticipantBuiltinTopicData participant_data;

        ret = local_participant->get_discovered_participants(ins_seq);
        if (ret == DDS_RETCODE_OK) {
            for (int i = 0; i < ins_seq._length; i++) {
                if (retreval_handle_seq(i, ins_seq, guid_num, ins_handle)) {          
                    local_participant->get_discovered_participant_data(participant_data, ins_handle);
                    discovery_info = (rti_participant_discovery_info_s*)(participant_data.user_data
                        .value.get_contiguous_buffer());
                    latest_discoveried_part_list.insert(guid_num);
                    if (discoveried_part_list.count(guid_num) == 0) {
                        discoveried_part_list.insert(guid_num);
                        if (discovery_info->born_time > monitor_born_timestamp) {
                            std::cout << "execute on callback." << std::endl;
                            print_guid_num(guid_num);
                            memcpy(h_info->guid.guidprefix.value, ins_handle.keyHash.value, 12);
                            memcpy(h_info->guid.entity_id.value, ins_handle.keyHash.value + 12, 4);
                            if (participant_data.participant_name.name) {
                                std::string name = std::string(participant_data.participant_name.name);
                                h_info->participant_name.length = name.length();
                                h_info->participant_name.str = new char[name.length() + 1]();
                                memcpy(h_info->participant_name.str, name.c_str(), name.length());
                            }
                            h_info->status = HMW_PARTICIPANT_ONLINE;
                            monitor_callback(h_info, monitor_callback_data);
                            if(h_info->participant_name.str) {  
                                delete h_info->participant_name.str;
                                h_info->participant_name.str = nullptr;
                            }
                        }
                    }
                }
            }

            for (it = discoveried_part_list.begin(); it != discoveried_part_list.end(); ) {
                if (latest_discoveried_part_list.count(*it) == 0) {
                    std::cout << "execute down callback." << std::endl;
                    print_guid_num(*it);
                    memcpy(ins_handle.keyHash.value, &(it->first_half), 8);
                    memcpy(ins_handle.keyHash.value, &(it->second_half), 8);
                    local_participant->get_discovered_participant_data(participant_data, ins_handle);
                    memcpy(h_info->guid.guidprefix.value, ins_handle.keyHash.value, 12);
                    memcpy(h_info->guid.entity_id.value, ins_handle.keyHash.value + 12, 4);
                    h_info->participant_name.length = 0;
                    h_info->participant_name.str = nullptr;
                    h_info->status = HMW_PARTICIPANT_OFFLINE_NORMALLY;
                    monitor_callback(h_info, monitor_callback_data);
                    it = discoveried_part_list.erase(it);
                }
                else {
                    ++it;
                }
            }
            latest_discoveried_part_list.clear();
        }
        std::this_thread::sleep_for(10s);
    }
    delete h_info;
}
