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
#include "ndds/ndds_c.h"
// #include "ndds/ndds_cpp.h"
#include "ndds/dds_c/dds_c_infrastructure_impl.h"
#include "hmw/allocator.h"
#include "hmw/error_handling.h"
#include "hmw/domain_participant.h"
#include "hmw/config_loader.h"
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"
#include "hmw_rticonnextdds/converter/StatusMaskConverter.hpp"
#include "hmw_rticonnextdds/converter/QosConverter.hpp"
#include "hmw_rticonnextdds/converter/RetTypeConverter.hpp"
#include "hmw_rticonnextdds/converter/GuidConverter.hpp"
#include "hmw_rticonnextdds/listener_impl/DomainParticipantListenerImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwDomainParticipantImpl.hpp"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/utils/ParticipantMonitor.hpp"

static hmw_ret_t delete_rtidds_participant(DDS_DomainParticipant* r_participant)
{
    DDS_DomainParticipantFactory* factory = DDS_DomainParticipantFactory_get_instance();
    DDS_ReturnCode_t retcode =
        DDS_DomainParticipantFactory_delete_participant(factory, r_participant);
    if (retcode != DDS_RETCODE_OK) {
        LOG_ERROR() << "rtidds delete_participant error " << retcode << LOG_ENDL;
        return HMW_RETCODE_ERROR;
    }
    return HMW_RETCODE_OK;
}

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
    DDS_DomainParticipantFactory* factory = DDS_DomainParticipantFactory_get_instance();

    DDS_DomainParticipantQos* r_qos = new DDS_DomainParticipantQos();
    DDS_DomainParticipantFactory_get_default_participant_qos(factory, r_qos);
    h_ret = QosConverter::GetInstance()->ConvertParticipantQosFromHmwToRtidds(qos, r_qos);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert domain participant qos failed." << LOG_ENDL;
        hmw_domain_participant_free(participant);
        return nullptr;
    }

    DomainParticipantListenerImpl* r_listener_impl =
        listener ? reinterpret_cast<DomainParticipantListenerImpl*>(listener->handle_) : nullptr;

    DDS_StatusMask r_mask = DDS_STATUS_MASK_NONE;
    h_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToRtidds(mask, &r_mask);
    if (HMW_RETCODE_OK != h_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert status mask failed." << LOG_ENDL;
        hmw_domain_participant_free(participant);
        return nullptr;
    }

    rti_participant_discovery_info_s participant_info;
    participant_info.born_time = rti_monitor_timestamp();
    participant_info.meta = 1;
    DDS_OctetSeq_from_array(&r_qos->user_data.value,
                            (DDS_Octet*)&participant_info,
                            sizeof(rti_participant_discovery_info_s));
    // r_qos->user_data.value.from_array((DDS_Octet*)&participant_info,
    //                                   sizeof(rti_participant_discovery_info_s));
    // DDSDomainParticipant* r_participant =
    //     DDSTheParticipantFactory->create_participant(domain_id, *r_qos, r_listener_impl, r_mask);

    DDS_DomainParticipant* r_participant = DDS_DomainParticipantFactory_create_participant(
        factory, domain_id, r_qos, r_listener_impl ? r_listener_impl->getListener() : NULL, r_mask);

    delete r_qos;
    if (!r_participant) {
        LOG_ERROR_WITH_LOCATION() << "create domain_participant failed." << LOG_ENDL;
        hmw_domain_participant_free(participant);
        return nullptr;
    }

    HmwDomainParticipantImpl* participant_impl =
        new HmwDomainParticipantImpl(r_participant, r_listener_impl);
    if (!participant_impl) {
        LOG_ERROR_WITH_LOCATION() << "create domain_participant_impl failed." << LOG_ENDL;
        hmw_domain_participant_free(participant);
        delete_rtidds_participant(r_participant);
        return nullptr;
    }

    if (r_listener_impl != nullptr && r_listener_impl->is_participant_monitor_callback_set()) {
        participant_impl->enable_participant_monitor();
        std::thread th(rti_participant_monitor, participant_impl);
        participant_impl->set_participant_monitor(th);
    }

    participant->handle_ = participant_impl;
    return participant;
}

hmw_ret_t hmw_delete_domain_participant(hmw_domain_participant_t* participant)
{
    HmwDomainParticipantImpl* participant_impl =
        reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_);

    if (participant_impl->get_participant_monitor_flag().load()) {
        participant_impl->disable_participant_monitor();
    }

    DDS_DomainParticipant* r_participant =
        static_cast<DDS_DomainParticipant*>(participant_impl->RtiddsDomainParticipant());
    hmw_ret_t h_ret = delete_rtidds_participant(r_participant);
    if (h_ret != HMW_RETCODE_OK) {
        LOG_ERROR_WITH_LOCATION() << "delete rtidds domain participant failed." << LOG_ENDL;
        return h_ret;
    }

    delete participant_impl;
    hmw_domain_participant_free(participant);
    return HMW_RETCODE_OK;
}

hmw_guid_t hmw_domain_participant_get_guid(hmw_domain_participant_t* participant)
{
    hmw_guid_t h_guid = {0};
    DDS_DomainParticipant* r_participant =
        (reinterpret_cast<HmwDomainParticipantImpl*>(participant->handle_))
            ->RtiddsDomainParticipant();
    DDS_InstanceHandle_t r_ins_handle;
    r_ins_handle = DDS_Entity_get_instance_handle(DDS_DomainParticipant_as_entity(r_participant));
    DDS_GUID_t r_guid;
    memcpy(r_guid.value, r_ins_handle.keyHash.value, DDS_GUID_LENGTH);
    GuidConverter::GetInstance()->ConvertGuidFromRtiddsToHmw(&r_guid, &h_guid);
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
