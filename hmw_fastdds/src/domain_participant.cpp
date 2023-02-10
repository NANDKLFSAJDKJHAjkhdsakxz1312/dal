#include <iostream>

#include "hmw/domain_participant.h"

hmw_domain_participant_t * hmw_create_domain_participant(
    DomainId_t domain_id,
    DomainParticipantQos * qos,
    hmw_domain_participant_listener_t * listener,
    StatusMask mask)
{
    std::cout << "hmw_create_domain_participant" << std::endl;
    return nullptr;
}

ReturnCode_t hmw_delete_domain_participant(hmw_domain_participant_t * a_participant)
{
    std::cout << "hmw_delete_domain_participant" << std::endl;
    return RETCODE_OK;
}