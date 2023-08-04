/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
*/

#include <iostream>
#include "hmw/allocator.h"
#include "hmw/error_handling.h"
#include "hmw/domain_participant.h"
#include "hmw/config_loader.h"
#include "hmw_fastdds/converter/StatusConverter.hpp"
#include "hmw_fastdds/converter/StatusMaskConverter.hpp"
#include "hmw_fastdds/converter/QosConverter.hpp"
#include "hmw_fastdds/converter/RetTypeConverter.hpp"
#include "hmw_fastdds/converter/GuidConverter.hpp"
#include "hmw_fastdds/listener_impl/DomainParticipantListenerImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_fastdds/utils/log.hpp"
#include "hmw_fastdds/config_manager/ConfigManager.hpp"
#include <fastdds/dds/domain/DomainParticipantFactory.hpp>

using namespace eprosima::fastdds::dds;

// PARTICIPANT
hmw_domain_participant_listener_t*
hmw_create_domain_participant_listener(hmw_domain_participant_listener_callbacks_t callbacks)
{
    hmw_domain_participant_listener_t* listener = hmw_domain_participant_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = (new DomainParticipantListenerImpl(callbacks));
    if (!listener->handle_) {
        LOG_ERROR() << "DomainParticipantListenerImpl memory allocation failed." << LOG_ENDL;
        hmw_domain_participant_listener_free(listener);
        return nullptr;
    }

    return listener;
}

hmw_ret_t hmw_delete_domain_participant_listener(hmw_domain_participant_listener_t* listener)
{
    DomainParticipantListenerImpl* listener_impl =
        reinterpret_cast<DomainParticipantListenerImpl*>(listener->handle_);
    if (listener_impl->ref_count_.Get() > 0) {
        LOG_ERROR() << "can't delete domain participant listener because it's entity still exist."
                    << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete listener_impl;
    hmw_domain_participant_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_domain_participant_t* hmw_create_domain_participant(hmw_domain_id domain_id,
                                                        hmw_domain_participant_qos_t* qos,
                                                        hmw_domain_participant_listener_t* listener,
                                                        hmw_status_mask_t mask)
{
    hmw_ret_t h_ret = HMW_RETCODE_OK;
    hmw_domain_participant_t* participant = hmw_domain_participant_allocate();
    if (!participant) {
        LOG_ERROR_WITH_LOCATION() << "hmw domain_participant allocate failed." << LOG_ENDL;
        return nullptr;
    }

    // if user doesn't call api to load config file, we will try to load config file by env.
    if (ConfigManager::GetInstance()->getConfigType() != ConfigManager::CONFIG_TYPE_SET_BY_API &&
        ConfigManager::GetInstance()->getConfigType() != ConfigManager::CONFIG_TYPE_SET_BY_ENV) {
        if (!ConfigManager::GetInstance()->loadConfigProfileByEnv()) {
            LOG_INFO() << "[configloader - code mode] success, "
                       << "no config file take effect." << LOG_ENDL;
        }
    }

    DomainParticipantQos f_qos;
    if (!ConfigManager::GetInstance()->getFastddsProfilePath().empty()) {
        try {
            DomainParticipantFactory::get_instance()->get_participant_qos_from_profile(
                "participant_profile", f_qos);
        }
        catch (...) {
            LOG_ERROR_WITH_LOCATION() << "participant qos in xml are not effective.";
        }
    } else {
        h_ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToFastdds(qos, &f_qos);
        if (HMW_RETCODE_OK != h_ret) {
            LOG_ERROR_WITH_LOCATION() << "convert domain participant qos failed." << LOG_ENDL;
            hmw_domain_participant_free(participant);
            return nullptr;
        }
    }

    StatusMask f_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert domain participant statusmask failed." << LOG_ENDL;
        hmw_domain_participant_free(participant);
        return nullptr;
    }

    DomainParticipantListenerImpl* f_listener =
        listener ? reinterpret_cast<DomainParticipantListenerImpl*>(listener->handle_) : nullptr;

    DomainParticipant* f_participant = DomainParticipantFactory::get_instance()->create_participant(
        domain_id, f_qos, f_listener, f_mask);
    if (!f_participant) {
        LOG_ERROR_WITH_LOCATION() << "create domain_participant failed." << LOG_ENDL;
        hmw_domain_participant_free(participant);
        return nullptr;
    }

    participant->handle_ = new HmwDomainParticipantImpl(f_participant, f_listener);
    return participant;
}

hmw_ret_t hmw_delete_domain_participant(hmw_domain_participant_t* participant)
{
    HmwDomainParticipantImpl* participant_impl =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_);
    DomainParticipant* f_participant = participant_impl->FastddsDomainParticipant();
    ReturnCode_t f_ret =
        DomainParticipantFactory::get_instance()->delete_participant(f_participant);

    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete domain participant failed." << LOG_ENDL;
        return h_ret;
    }

    delete participant_impl;
    hmw_domain_participant_free(participant);
    return HMW_RETCODE_OK;
}

hmw_guid_t hmw_domain_participant_get_guid(hmw_domain_participant_t* participant)
{
    hmw_guid_t h_guid = {0};
    auto f_participant = reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
                             ->FastddsDomainParticipant();
    auto f_guid = f_participant->guid();
    GuidConverter::GetInstance()->ConvertGuidFromFastddsToHmw(&f_guid, &h_guid);
    return h_guid;
}

void hmw_domain_participant_listener_set_participant_monitor_callback(
    hmw_domain_participant_listener_t* listener,
    hmw_participant_monitor_callback callback,
    void* callback_data)
{
    auto listener_impl = reinterpret_cast<DomainParticipantListenerImpl*>(listener->handle_);
    listener_impl->set_participant_monitor_callback(callback);
    listener_impl->set_participant_monitor_callback_data(callback_data);
}

hmw_ret_t hmw_domain_participant_delete_contained_entities(hmw_domain_participant_t* participant)
{
    if (!participant)
        return HMW_RETCODE_BAD_PARAMETER;

    auto f_participant = reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)
                             ->FastddsDomainParticipant();
    if (!f_participant)
        return HMW_RETCODE_BAD_PARAMETER;

    ReturnCode_t f_ret = f_participant->delete_contained_entities();
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToHmw(f_ret);
}
