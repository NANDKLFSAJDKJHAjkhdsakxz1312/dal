#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>
#include "hmw_rticonnextdds/utils/ParticipantMonitor.hpp"

using namespace std::chrono_literals;

static void monitor_callback(hmw_participant_monitor_info_t* monitor_info, void* data)
{
    (void*)data;
    int i;
    std::string participant_name;
    if (monitor_info->participant_name.length) {
        participant_name =
            std::string(monitor_info->participant_name.str, monitor_info->participant_name.length);
    }

    switch (monitor_info->status) {
        case HMW_PARTICIPANT_ONLINE:
            std::cout << "[HMW_PARTICIPANT_ONLINE] guid:";
            break;
        case HMW_PARTICIPANT_OFFLINE_NORMALLY:
            std::cout << "[HMW_PARTICIPANT_OFFLINE_NORMALLY] guid:";
            break;
        case HMW_PARTICIPANT_OFFLINE_ABNORMALLY:
            std::cout << "[HMW_PARTICIPANT_OFFLINE_ABNORMALLY] guid:";
            break;
        default:
            break;
    }
    for (i = 0; i < GUIDPREFIX_SIZE; i++) {
        std::cout << std::hex << std::setfill('0') << std::setw(2)
                  << (int)(monitor_info->guid.guidprefix.value[i]);
    }
    for (i = 0; i < ENTITYID_SIZE; i++) {
        std::cout << std::hex << std::setfill('0') << std::setw(2)
                  << (int)(monitor_info->guid.entity_id.value[i]);
    }
    if (monitor_info->participant_name.length) {
        std::cout << ", participant_name: " << participant_name;
    }
    std::cout << std::endl;
}

int main(int argc, char* argv[])
{
    std::cout << "===================================================================" << std::endl;
    std::cout << "[CMD] hmw_rtidds_monitor <domainID>  # default <domainID> is 0." << std::endl;
    std::cout << "===================================================================" << std::endl;

    uint32_t domainid = 0;
    if (argc == 2) {
        domainid = std::atoi(argv[1]);
    }
    std::cout << "Monitor is watching domain : " << domainid << std::endl;

    hmw_ret_t ret;

    hmw_domain_participant_listener_callbacks_t participant_callbacks = {0};

    hmw_domain_participant_listener_t* participant_listener =
        hmw_create_domain_participant_listener(participant_callbacks);

    // 这一步中应当使用ParticipantListenerImpl提供的接口将monitor_callback传递给
    // ParticipantMonitor单例的callbacklist。
    hmw_domain_participant_listener_set_participant_monitor_callback(
        participant_listener, monitor_callback, nullptr);

    // 这一步最后应当把domainID传递给ParticipantMonitor单例并判断是否有对应的thread,
    // 没有则创建thread并更新引用计数器。
    hmw_domain_participant_t* participant = hmw_create_domain_participant(
        domainid, HMW_PARTICIPANT_QOS_DEFAULT, participant_listener, HMW_ANY_STATUS);

    std::this_thread::sleep_for(std::chrono::seconds(150));

    hmw_delete_domain_participant(participant);

    hmw_delete_domain_participant_listener(participant_listener);
}
