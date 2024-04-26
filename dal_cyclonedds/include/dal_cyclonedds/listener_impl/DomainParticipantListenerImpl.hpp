/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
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