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

#ifndef _DAL_CYCLONEDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_
#define _DAL_CYCLONEDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_

#include "dds/dds.h"
#include "dal/domain_participant.h"
#include "dal/topic.h"
#include "dal/publisher.h"
#include "dal/subscriber.h"
#include "dal/participant_monitor.h"
#include "dal_cyclonedds/converter/StatusConverter.hpp"
#include "dal_cyclonedds/converter/GuidConverter.hpp"
#include "dal_cyclonedds/utils/ReferenceCount.hpp"

class DomainParticipantListenerImpl
{
public:
    DomainParticipantListenerImpl(dal_domain_participant_listener_callbacks_t callbacks);
    ~DomainParticipantListenerImpl();

    void set_participant_monitor_callback(dal_participant_monitor_callback callback);
    void set_participant_monitor_callback_data(void* data);
    dal_participant_monitor_callback get_participant_monitor_callback();
    void* get_participant_monitor_callback_data();

    ReferenceCount ref_count_;
    dds_listener_t* CycloneDDSListener();

private:
    dal_domain_participant_listener_callbacks_t callbacks_;
    dds_listener_t* c_listener_ = nullptr;

    dal_participant_monitor_callback participant_monitor_callback_;
    // offer callback the ability to access external resources, like binding
    // parameters;
    void* participant_monitor_callback_data_;

};

#endif  // _DAL_CYCLONEDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_