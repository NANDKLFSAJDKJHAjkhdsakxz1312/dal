#include <iostream>
#include <iomanip>
#include "hmw/domain_participant.h"
#include "hmw/participant_monitor.h"
#include "hmw_cyclonedds/rtps/GuidUtils.hpp"
#include "hmw_cyclonedds/entity_impl/HmwDomainParticipantImpl.hpp"

static void monitor_callback(hmw_participant_monitor_info_t* monitor_info, void* data)
{
    (void*)data;
    int i;
    std::string participant_name;
    if (monitor_info->participant_name.length) {
        participant_name = std::string(monitor_info->participant_name.str, monitor_info->participant_name.length);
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
        std::cout << std::setfill('0') << std::setw(2)
                  << (int)(monitor_info->guid.guidprefix.value[i]);
    }

    std::cout << " participant_name: " << participant_name << std::endl;
}

int main (int argc, char *argv[])
{
    std::cout << "===================================================================" << std::endl;
    std::cout << "[CMD] hmw_cyclonedds_monitor <domainID>  # default <domainID> is 0." << std::endl;
    std::cout << "===================================================================" << std::endl;

    uint32_t domainid = 0;
    if (argc == 2) {
        domainid = std::atoi(argv[1]);
    }
    std::cout << "Monitor is watching domain : " << domainid << std::endl;

    hmw_ret_t ret;
<<<<<<< HEAD
    hmw_guid_t participant_guid = {0};
=======
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
    
    hmw_domain_participant_listener_callbacks_t participant_callbacks = {0};
    
    hmw_domain_participant_listener_t* participant_listener =
        hmw_create_domain_participant_listener(participant_callbacks);
    
<<<<<<< HEAD
    hmw_domain_participant_listener_set_participant_monitor_callback(
        participant_listener, monitor_callback, &domainid);

    hmw_domain_participant_t* participant = hmw_create_domain_participant(
        domainid, HMW_PARTICIPANT_QOS_DEFAULT, participant_listener, HMW_ANY_STATUS);
    participant_guid = hmw_domain_participant_get_guid(participant);
=======
    // 这一步中应当使用ParticipantListenerImpl提供的接口将monitor_callback传递给ParticipantMonitor单例的callback list。
    hmw_domain_participant_listener_set_participant_monitor_callback(
        participant_listener, monitor_callback, nullptr);

    // 这一步最后应当把domainID传递给ParticipantMonitor单例并判断是否有对应的thread，没有则创建thread并更新引用计数器。
    hmw_domain_participant_t* participant = hmw_create_domain_participant(
        domainid, HMW_PARTICIPANT_QOS_DEFAULT, participant_listener, HMW_ANY_STATUS);
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1

    hmw_delete_domain_participant(participant);

    hmw_delete_domain_participant_listener(participant_listener);
}
