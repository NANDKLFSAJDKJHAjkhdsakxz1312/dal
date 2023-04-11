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
#include "hmw_greenstonedds/converter/StatusConverter.hpp"
#include "hmw_greenstonedds/converter/StatusMaskConverter.hpp"
#include "hmw_greenstonedds/converter/QosConverter.hpp"
#include "hmw_greenstonedds/converter/RetTypeConverter.hpp"
#include "hmw_greenstonedds/converter/GuidConverter.hpp"
#include "hmw_greenstonedds/listener_impl/DomainParticipantListenerImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_greenstonedds/utils/log.hpp"
#include "hmw_greenstonedds/hmw/GsddsConfigLoaderInfo.hpp"

using namespace DDS;
using namespace dds::core;
using namespace dds::domain;

extern GsddsConfigLoaderInfo gs_conf;

// PARTICIPANT
hmw_domain_participant_listener_t*
hmw_create_domain_participant_listener(hmw_domain_participant_listener_callbacks_t callbacks)
{
    hmw_domain_participant_listener_t* listener = hmw_domain_participant_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new DomainParticipantListenerImpl(callbacks);
    if (!listener->handle_) {
        LOG_ERROR() << "DomainParticipantListenerImpl memory allocation failed." << LOG_ENDL;
        hmw_domain_participant_listener_free(listener);
        return nullptr;
    }

    return listener;
}

hmw_ret_t hmw_delete_domain_participant_listener(hmw_domain_participant_listener_t* listener)
{
    if (listener == nullptr || listener->handle_ == nullptr) {
        LOG_ERROR() << "can't delete domain participant listener because it's nullptr." << LOG_ENDL;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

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
    hmw_domain_participant_t* h_participant = hmw_domain_participant_allocate();
    if (h_participant == nullptr) {
        return nullptr;
    }
    hmw_ret_t h_ret = HMW_RETCODE_OK;

    GsParticipantQosPtr g_qos = std::make_shared<DomainParticipantQos>();
    if (gs_conf.participant_qos) {
        g_qos = gs_conf.participant_qos;
    }

    // h_ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToGsdds(qos, g_qos);
    // if (HMW_RETCODE_OK != h_ret) {
    //     LOG_ERROR_WITH_LOCATION() << "convert domain participant qos failed." << LOG_ENDL;
    //     hmw_domain_participant_free(h_participant);
    //     return nullptr;
    // }

    StatusMask g_mask;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToGsdds(mask, &g_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert domain participant statusmask failed." << LOG_ENDL;
        hmw_domain_participant_free(h_participant);
        return nullptr;
    }

    DomainParticipantListenerImpl* g_listener =
        (listener && listener->handle_) ?
            reinterpret_cast<DomainParticipantListenerImpl*>(listener->handle_) :
            nullptr;

    DomainParticipantFactory* factory = DomainParticipantFactory::get_instance();
    DomainParticipant* g_participant =
        factory->create_participant(domain_id, *g_qos, nullptr, mask);
    if (!g_participant) {
        LOG_ERROR_WITH_LOCATION() << "create domain_participant failed." << LOG_ENDL;
        hmw_domain_participant_free(h_participant);
        return nullptr;
    }

    h_participant->handle_ = new HmwDomainParticipantImpl(g_participant, g_listener);
    return h_participant;
}

hmw_ret_t hmw_delete_domain_participant(hmw_domain_participant_t* participant)
{
    if (participant == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Double free." << LOG_ENDL;
        return HMW_RETCODE_OK;
    }
    if (participant->handle_ == nullptr) {
        hmw_domain_participant_free(participant);
        return HMW_RETCODE_OK;
    }

    HmwDomainParticipantImpl* participant_impl =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_);
    dds::domain::DomainParticipant* g_participant = participant_impl->GsddsDomainParticipant();

    uint32_t g_ret =
        dds::domain::DomainParticipantFactory::get_instance()->delete_participant(g_participant);
    hmw_ret_t h_ret = RetTypeConverter::GetInstance()->ConvertRetFromGsddsToHmw(g_ret);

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
    hmw_guid_t guid = {0};
    if (participant == nullptr || participant->handle_ == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "Invalid domain participant." << LOG_ENDL;
        return guid;
    }
    auto g_participant =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_)->GsddsDomainParticipant();
    auto g_guid = GuidConverter::GetInstance()->FetchGuidFromInstanceHandle(
        g_participant->get_instance_handle());
    guid = GuidConverter::GetInstance()->ConvertGuidFromGsddsToHmw(g_guid);
    return guid;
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
