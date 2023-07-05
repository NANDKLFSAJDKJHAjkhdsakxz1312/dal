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
#include <dlfcn.h>
#include <gnu/lib-names.h>
#include "hmw/allocator.h"
#include "hmw/error_handling.h"
#include "hmw/domain_participant.h"
#include "hmw/config_loader.h"
#include "hmw_cyclonedds/converter/StatusConverter.hpp"
#include "hmw_cyclonedds/converter/StatusMaskConverter.hpp"
#include "hmw_cyclonedds/converter/QosConverter.hpp"
#include "hmw_cyclonedds/converter/RetTypeConverter.hpp"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"
#include "hmw_cyclonedds/listener_impl/DomainParticipantListenerImpl.hpp"
#include "hmw_cyclonedds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_cyclonedds/utils/log.hpp"
#include "hmw_cyclonedds/utils/ParticipantMonitor.hpp"
#include "hmw_cyclonedds/utils/DomainConfigMap.hpp"
#include "dds/ddsrt/environ.h"
#include "dds/ddsrt/expand_vars.h"
#include "dds/ddsrt/heap.h"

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

    dds_entity_t domain_from_conf = -1;
    std::string multicast_conf = "";
    std::string unicast_conf = "";
    if (qos) {
        QosConverter::GetInstance()->SetMulticastToCycloneddsParticipantQos(qos, multicast_conf);
        QosConverter::GetInstance()->SetUnicastToCycloneddsParticipantQos(qos, unicast_conf);
    }
    try {
        domain_from_conf = DomainConfigMap::GetInstance()->GetDomainConfig(domain_id);
        if (domain_from_conf == -1) {
            if (!multicast_conf.empty() || !unicast_conf.empty()) {
                char *domain_config = NULL;
                domain_config = ddsrt_expand_envvars((multicast_conf + unicast_conf).c_str(), domain_id);
                domain_from_conf = dds_create_domain(domain_id, domain_config);
                ddsrt_free(domain_config);
            }
            else {
                const char *domain_config = NULL;
                ddsrt_getenv("CYCLONEDDS_URI", &domain_config);
                domain_from_conf = dds_create_domain(domain_id, domain_config);
            }
        }
        DomainConfigMap::GetInstance()->AddDomainConfig(domain_id, domain_from_conf);
    }
    catch (...) {
        LOG_ERROR_WITH_LOCATION() << "load domain configuration xml string failed.";
    }

    dds_qos_t *c_qos = dds_create_qos();
    h_ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToCyclonedds(qos, c_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert domain participant qos failed." << LOG_ENDL;
        hmw_domain_participant_free(participant);
        dds_delete_qos(c_qos);
        return nullptr;
    }

    DomainParticipantListenerImpl* c_listener_impl =
        listener ? reinterpret_cast<DomainParticipantListenerImpl*>(listener->handle_) : nullptr;

    dds_listener_t *c_listener = NULL;
    if (c_listener_impl != nullptr) {
        c_listener = c_listener_impl->CycloneDDSListener();
    }

    hmw_participant_monitor_callback monitor_callback = nullptr;
    if (c_listener_impl != nullptr) {
        monitor_callback = c_listener_impl->get_participant_monitor_callback();
    }

    participant_born_info_s participant_born_info;
    participant_born_info.born_time_ = dds_time();
    if (monitor_callback != nullptr) {
        participant_born_info.monitor_flag_ = 1;
    }
    dds_qset_userdata(c_qos, &participant_born_info, sizeof(participant_born_info_s));

    dds_entity_t c_participant = -1;
    // TODO: if listener of participant-monitor's reader is enabled, outer participant's listener need be NULL.
    // issue for CycloneDDS : [https://github.com/eclipse-cyclonedds/cyclonedds/issues/1706]
    c_participant = dds_create_participant(domain_id, c_qos, c_listener);
    dds_delete_qos(c_qos);

    if (c_participant < 0) {
        LOG_ERROR_WITH_LOCATION() << "create domain_participant failed." << LOG_ENDL;
        if (domain_from_conf > 0) {
            DomainConfigMap::GetInstance()->DeleteDomainConfig(domain_id);
            domain_from_conf = -1;
        }
        hmw_domain_participant_free(participant);
        return nullptr;
    }

    HmwDomainParticipantImpl *participant_impl = new HmwDomainParticipantImpl(c_participant, c_listener_impl);
    if (domain_from_conf > 0) {
        participant_impl->SetDomainFromConf(domain_from_conf);
    }
    participant->handle_ = participant_impl;

    if (monitor_callback != nullptr) {
        hmw_guid_t h_guid = {0};
        h_guid = hmw_domain_participant_get_guid(participant);

        ParticipantMonitor& pm = ParticipantMonitor::GetInstance();
        void* mc_data = c_listener_impl->get_participant_monitor_callback_data();
        pm.SetMonitor(c_participant, monitor_callback, mc_data);
    }
    return participant;
}

hmw_ret_t hmw_delete_domain_participant(hmw_domain_participant_t* participant)
{
    HmwDomainParticipantImpl* participant_impl =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_);

    dds_domainid_t domain_id;
    dds_entity_t c_participant = participant_impl->CycloneddsDomainParticipant();
    dds_return_t c_ret = dds_get_domainid(c_participant, &domain_id);
    if (DDS_RETCODE_OK != c_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete domain participant failed." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    c_ret = dds_delete(c_participant);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromCycloneddsToHmw(c_ret);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete domain participant failed." << LOG_ENDL;
        return h_ret;
    }

    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete domain from config failed." << LOG_ENDL;
        return h_ret;
    }

    bool ret = DomainConfigMap::GetInstance()->DeleteDomainConfig(domain_id);
    if (!ret) {
        LOG_ERROR_WITH_LOCATION() << "delete domain participant failed." << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }

    delete participant_impl;
    hmw_domain_participant_free(participant);
    return HMW_RETCODE_OK;
}

hmw_guid_t hmw_domain_participant_get_guid(hmw_domain_participant_t* participant)
{
    hmw_guid_t h_guid = {0};
    dds_entity_t c_participant = (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
                             ->CycloneddsDomainParticipant();
    dds_guid_t c_guid;
    if (dds_get_guid(c_participant, &c_guid) != DDS_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "get domain participant guid failed." << LOG_ENDL;
        return h_guid;
    }
    ddsi_guid_t c_guid_s;
    memcpy(&c_guid_s, &c_guid, sizeof(ddsi_guid_t));
    GuidConverter::GetInstance()->ConvertGuidFromCycloneddsToHmw(&c_guid_s, &h_guid);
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
    return HMW_RETCODE_OK;
}
