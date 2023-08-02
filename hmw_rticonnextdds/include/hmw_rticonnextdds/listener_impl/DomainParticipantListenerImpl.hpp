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

#ifndef _HMW_RTICONNEXTDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_
#define _HMW_RTICONNEXTDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_

#include <thread>
#include <atomic>
#include "ndds/ndds_c.h"
// #include "ndds/ndds_cpp.h"
#include "hmw/domain_participant.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"
#include "hmw/participant_monitor.h"
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"
#include "hmw_rticonnextdds/converter/GuidConverter.hpp"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"

class DomainParticipantListenerImpl
{
public:
    DomainParticipantListenerImpl(hmw_domain_participant_listener_callbacks_t callbacks);
    ~DomainParticipantListenerImpl();

    void set_participant_monitor_callback(hmw_participant_monitor_callback callback);
    void set_participant_monitor_callback_data(void* data);
    hmw_participant_monitor_callback get_participant_monitor_callback();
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
    hmw_domain_participant_listener_callbacks_t callbacks_;
    hmw_participant_monitor_callback participant_monitor_callback_;
    DDS_DomainParticipantListener* rti_partcipant_listener_;
    // offer callback the ability to access external resources, like binding
    // parameters;
    void* participant_monitor_callback_data_;
    bool participant_monitor_callback_is_set_ = false;
};

#endif  // _HMW_RTICONNEXTDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_