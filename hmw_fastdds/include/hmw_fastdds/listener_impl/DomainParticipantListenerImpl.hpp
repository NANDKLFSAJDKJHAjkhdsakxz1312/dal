/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#ifndef _HMW_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_
#define _HMW_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_

#include "hmw/domain_participant.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"
#include "hmw/participant_monitor.h"
#include "hmw_fastdds//utils/ReferenceCount.hpp"
#include "hmw_fastdds/converter/StatusConverter.hpp"
#include "hmw_fastdds/converter/GuidConverter.hpp"

#include <fastdds/dds/domain/DomainParticipantListener.hpp>

using namespace eprosima::fastdds::dds;
using namespace eprosima::fastrtps::rtps;

class DomainParticipantListenerImpl : public DomainParticipantListener
{
public:
    explicit DomainParticipantListenerImpl(
        hmw_domain_participant_listener_callbacks_t callbacks);

    ~DomainParticipantListenerImpl() override;

    void on_inconsistent_topic(Topic* topic,
                               InconsistentTopicStatus status) override;

    void on_liveliness_lost(DataWriter* writer,
                            const LivelinessLostStatus& status) override;

    void on_offered_deadline_missed(
        DataWriter* writer, const OfferedDeadlineMissedStatus& status) override;

    void on_offered_incompatible_qos(
        DataWriter* writer,
        const OfferedIncompatibleQosStatus& status) override;

    void on_data_on_readers(Subscriber* sub) override;

    void on_sample_lost(DataReader* reader,
                        const SampleLostStatus& status) override;

    void on_data_available(DataReader* reader) override;

    void on_sample_rejected(DataReader* reader,
                            const SampleRejectedStatus& status) override;

    void on_liveliness_changed(DataReader* reader,
                               const LivelinessChangedStatus& status) override;

    void
    on_requested_deadline_missed(DataReader* reader,
                                 const DeadlineMissedStatus& status) override;

    void on_requested_incompatible_qos(
        DataReader* reader,
        const RequestedIncompatibleQosStatus& status) override;

    void on_publication_matched(DataWriter* writer,
                                const PublicationMatchedStatus& info) override;

    void
    on_subscription_matched(DataReader* reader,
                            const SubscriptionMatchedStatus& info) override;

    void on_participant_discovery(DomainParticipant* participant,
                                  ParticipantDiscoveryInfo&& info) override;

    void
    set_participant_monitor_callback(hmw_participant_monitor_callback callback);

    void set_participant_monitor_callback_data(void* data);

    ReferenceCount ref_count;

private:
    hmw_domain_participant_listener_callbacks_t callbacks_;
    hmw_participant_monitor_callback participant_monitor_callback_;
    // offer callback the ability to access external resources, like binding
    // parameters;
    void* participant_monitor_callback_data_;
};

#endif  // _HMW_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_