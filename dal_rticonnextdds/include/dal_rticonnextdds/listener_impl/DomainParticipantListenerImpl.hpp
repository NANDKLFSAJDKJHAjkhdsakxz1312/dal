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

#ifndef _DAL_RTICONNEXTDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_
#define _DAL_RTICONNEXTDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_

#include <thread>
#include <atomic>
#include "ndds/ndds_c.h"
#include "dal/domain_participant.h"
#include "dal/topic.h"
#include "dal/publisher.h"
#include "dal/subscriber.h"
#include "dal/participant_monitor.h"
#include "dal_rticonnextdds/converter/StatusConverter.hpp"
#include "dal_rticonnextdds/converter/GuidConverter.hpp"
#include "dal_rticonnextdds/utils/ReferenceCount.hpp"

class DomainParticipantListenerImpl
{
public:
    DomainParticipantListenerImpl(dal_domain_participant_listener_callbacks_t callbacks);
    ~DomainParticipantListenerImpl();

    void set_participant_monitor_callback(dal_participant_monitor_callback callback);
    void set_participant_monitor_callback_data(void* data);
    dal_participant_monitor_callback get_participant_monitor_callback();
    void* get_participant_monitor_callback_data();
    bool is_participant_monitor_callback_set();
    ReferenceCount ref_count_;

    DDS_DomainParticipantListener* getListener();

    static void on_publication_matched(void* listener_data,
                                       DDS_DataWriter* writer,
                                       const DDS_PublicationMatchedStatus* status);

    static void on_subscription_matched(void* listener_data,
                                        DDS_DataReader* reader,
                                        const DDS_SubscriptionMatchedStatus* status);

    static void on_inconsistent_topic(void* listener_data,
                                      DDS_Topic* topic,
                                      const DDS_InconsistentTopicStatus* status);

    static void on_liveliness_lost(void* listener_data,
                                   DDS_DataWriter* writer,
                                   const DDS_LivelinessLostStatus* status);

    static void on_offered_deadline_missed(void* listener_data,
                                           DDS_DataWriter* writer,
                                           const DDS_OfferedDeadlineMissedStatus* status);

    static void on_offered_incompatible_qos(void* listener_data,
                                            DDS_DataWriter* writer,
                                            const DDS_OfferedIncompatibleQosStatus* status);

    static void on_data_on_readers(void* listener_data, DDS_Subscriber* sub);

    static void
    on_sample_lost(void* listener_data, DDS_DataReader* reader, const DDS_SampleLostStatus* status);

    static void on_data_available(void* listener_data, DDS_DataReader* reader);

    static void on_sample_rejected(void* listener_data,
                                   DDS_DataReader* reader,
                                   const DDS_SampleRejectedStatus* status);

    static void on_liveliness_changed(void* listener_data,
                                      DDS_DataReader* reader,
                                      const DDS_LivelinessChangedStatus* status);

    static void on_requested_deadline_missed(void* listener_data,
                                             DDS_DataReader* reader,
                                             const DDS_RequestedDeadlineMissedStatus* status);

    static void on_requested_incompatible_qos(void* listener_data,
                                              DDS_DataReader* reader,
                                              const DDS_RequestedIncompatibleQosStatus* status);

    static void on_publication_matched_dummy(void* listener_data,
                                             DDS_DataWriter* writer,
                                             const DDS_PublicationMatchedStatus* status);

    static void on_subscription_matched_dummy(void* listener_data,
                                              DDS_DataReader* reader,
                                              const DDS_SubscriptionMatchedStatus* status);

    static void on_inconsistent_topic_dummy(void* listener_data,
                                            DDS_Topic* topic,
                                            const DDS_InconsistentTopicStatus* status);

    static void on_liveliness_lost_dummy(void* listener_data,
                                         DDS_DataWriter* writer,
                                         const DDS_LivelinessLostStatus* status);

    static void on_offered_deadline_missed_dummy(void* listener_data,
                                                 DDS_DataWriter* writer,
                                                 const DDS_OfferedDeadlineMissedStatus* status);

    static void on_offered_incompatible_qos_dummy(void* listener_data,
                                                  DDS_DataWriter* writer,
                                                  const DDS_OfferedIncompatibleQosStatus* status);

    static void on_data_on_readers_dummy(void* listener_data, DDS_Subscriber* sub);

    static void on_sample_lost_dummy(void* listener_data,
                                     DDS_DataReader* reader,
                                     const DDS_SampleLostStatus* status);

    static void on_data_available_dummy(void* listener_data, DDS_DataReader* reader);

    static void on_sample_rejected_dummy(void* listener_data,
                                         DDS_DataReader* reader,
                                         const DDS_SampleRejectedStatus* status);

    static void on_liveliness_changed_dummy(void* listener_data,
                                            DDS_DataReader* reader,
                                            const DDS_LivelinessChangedStatus* status);

    static void on_requested_deadline_missed_dummy(void* listener_data,
                                                   DDS_DataReader* reader,
                                                   const DDS_RequestedDeadlineMissedStatus* status);

    static void
    on_requested_incompatible_qos_dummy(void* listener_data,
                                        DDS_DataReader* reader,
                                        const DDS_RequestedIncompatibleQosStatus* status);

private:
    dal_domain_participant_listener_callbacks_t callbacks_;
    dal_participant_monitor_callback participant_monitor_callback_;
    DDS_DomainParticipantListener* rti_partcipant_listener_;
    // offer callback the ability to access external resources, like binding
    // parameters;
    void* participant_monitor_callback_data_;
    bool participant_monitor_callback_is_set_ = false;
};

#endif  // _DAL_RTICONNEXTDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_