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

#ifndef _HMW_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_
#define _HMW_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_

#include <greenstoneDDS/dcps/domain/DomainParticipantListener.h>

#include "hmw/domain_participant.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"
#include "hmw/participant_monitor.h"
#include "hmw_greenstonedds/utils/ReferenceCount.hpp"
#include "hmw_greenstonedds/converter/StatusConverter.hpp"
#include "hmw_greenstonedds/converter/GuidConverter.hpp"

class DomainParticipantListenerImpl : public dds::domain::DomainParticipantListener
{
public:
    typedef dds::topic::Topic* Topic_out;
    typedef dds::pub::DataWriter* DataWriter_out;

public:
    explicit DomainParticipantListenerImpl(hmw_domain_participant_listener_callbacks_t callbacks);

    ~DomainParticipantListenerImpl() override;

    void on_inconsistent_topic(Topic_out topic,
                               dds::core::status::InconsistentTopicStatus& status) override;

    void on_liveliness_lost(DataWriter_out dataWriter,
                            dds::core::status::LivelinessLostStatus& status) override;

    void on_offered_deadline_missed(
        DataWriter_out dataWriter,
        const dds::core::status::OfferedDeadlineMissedStatus& status) override;

    void on_offered_incompatible_qos(
        DataWriter_out writer,
        const dds::core::status::OfferedIncompatibleQosStatus& status) override;

    void on_data_on_readers(dds::sub::Subscriber_ptr subscriber) override;

    void on_sample_lost(DataReader_out reader,
                        dds::core::status::SampleLostStatus& status) override;

    void on_data_available(DataReader_out reader) override;

    void on_sample_rejected(DataReader_out reader,
                            dds::core::status::SampleRejectedStatus& status) override;

    void on_liveliness_changed(DataReader_out reader,
                               dds::core::status::LivelinessChangedStatus& status) override;

    void
    on_requested_deadline_missed(DataReader_out reader,
                                 dds::core::status::RequestedDeadlineMissedStatus& status) override;

    void on_requested_incompatible_qos(
        DataReader_out reader, dds::core::status::RequestedIncompatibleQosStatus& status) override;

    void on_publication_matched(DataWriter_out writer,
                                const dds::core::status::PublicationMatchedStatus& status) override;

    void on_subscription_matched(DataReader_out reader,
                                 dds::core::status::SubscriptionMatchedStatus& status) override;

    // SWIFT doesn't have "ParticipantDiscoveryInfo"
    // void on_participant_discovery(dds::domain::DomainParticipant* participant,
    //                               ParticipantDiscoveryInfo&& info) ;

    void set_participant_monitor_callback(hmw_participant_monitor_callback callback);

    void set_participant_monitor_callback_data(void* data);

    ReferenceCount ref_count_;

private:
    hmw_domain_participant_listener_callbacks_t callbacks_;
    hmw_participant_monitor_callback participant_monitor_callback_;
    // offer callback the ability to access external resources, like binding
    // parameters;
    void* participant_monitor_callback_data_;
};

#endif  // _HMW_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_