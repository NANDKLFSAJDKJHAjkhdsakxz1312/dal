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

#ifndef _DAL_FASTDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_
#define _DAL_FASTDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_

#include "dal/domain_participant.h"
#include "dal/topic.h"
#include "dal/publisher.h"
#include "dal/subscriber.h"
#include "dal/participant_monitor.h"
#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/converter/StatusConverter.hpp"
#include "dal_fastdds/converter/GuidConverter.hpp"
#include <fastdds/dds/domain/DomainParticipantListener.hpp>

using namespace eprosima::fastdds::dds;
using namespace eprosima::fastrtps::rtps;

class DomainParticipantListenerImpl : public DomainParticipantListener
{
public:
    explicit DomainParticipantListenerImpl(dal_domain_participant_listener_callbacks_t callbacks);
    ~DomainParticipantListenerImpl() override;

    void on_inconsistent_topic(Topic* topic, InconsistentTopicStatus status) override;

    void on_liveliness_lost(DataWriter* writer, const LivelinessLostStatus& status) override;

    void on_offered_deadline_missed(DataWriter* writer,
                                    const OfferedDeadlineMissedStatus& status) override;

    void on_offered_incompatible_qos(DataWriter* writer,
                                     const OfferedIncompatibleQosStatus& status) override;

    void on_data_on_readers(Subscriber* sub) override;

    void on_sample_lost(DataReader* reader, const SampleLostStatus& status) override;

    void on_data_available(DataReader* reader) override;

    void on_sample_rejected(DataReader* reader, const SampleRejectedStatus& status) override;

    void on_liveliness_changed(DataReader* reader, const LivelinessChangedStatus& status) override;

    void on_requested_deadline_missed(DataReader* reader,
                                      const DeadlineMissedStatus& status) override;

    void on_requested_incompatible_qos(DataReader* reader,
                                       const RequestedIncompatibleQosStatus& status) override;

    void on_publication_matched(DataWriter* writer, const PublicationMatchedStatus& info) override;

    void on_subscription_matched(DataReader* reader,
                                 const SubscriptionMatchedStatus& info) override;

    void on_participant_discovery(DomainParticipant* participant,
                                  ParticipantDiscoveryInfo&& info) override;

    void set_participant_monitor_callback(dal_participant_monitor_callback callback);

    void set_participant_monitor_callback_data(void* data);

    ReferenceCount ref_count_;

private:
    dal_domain_participant_listener_callbacks_t callbacks_;
    dal_participant_monitor_callback participant_monitor_callback_;
    // offer callback the ability to access external resources, like binding
    // parameters;
    void* participant_monitor_callback_data_;
};

#endif  // _DAL_FASTDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_