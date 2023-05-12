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

#ifndef _HMW_CYCLONEDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_
#define _HMW_CYCLONEDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_

#include "cyclonedds/dds/dds.h"
#include "hmw/domain_participant.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"
#include "hmw/participant_monitor.h"
<<<<<<< HEAD
#include "hmw_cyclonedds/utils/ReferenceCount.hpp"
#include "hmw_cyclonedds/converter/StatusConverter.hpp"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"
=======
#include "hmw_cyclonedds/converter/StatusConverter.hpp"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"
#include "hmw_cyclonedds/utils/ReferenceCount.hpp"
#include "hmw_cyclonedds/utils/ParticipantMonitor.hpp"
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1

class DomainParticipantListenerImpl
{
public:
    DomainParticipantListenerImpl(hmw_domain_participant_listener_callbacks_t callbacks);
    ~DomainParticipantListenerImpl();

    void set_participant_monitor_callback(hmw_participant_monitor_callback callback);
<<<<<<< HEAD

    void set_participant_monitor_callback_data(void* data);
=======
    void set_participant_monitor_callback_data(void* data);
    hmw_participant_monitor_callback get_participant_monitor_callback();
    void* get_participant_monitor_callback_data();
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1

    ReferenceCount ref_count_;
    dds_listener_t* CycloneDDSListener();

private:
    hmw_domain_participant_listener_callbacks_t callbacks_;
    dds_listener_t* c_listener_ = nullptr;
<<<<<<< HEAD
    dds_entity_t sd_participant_ = -1;
=======
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1

    hmw_participant_monitor_callback participant_monitor_callback_;
    // offer callback the ability to access external resources, like binding
    // parameters;
    void* participant_monitor_callback_data_;
    
};

#endif  // _HMW_CYCLONEDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_