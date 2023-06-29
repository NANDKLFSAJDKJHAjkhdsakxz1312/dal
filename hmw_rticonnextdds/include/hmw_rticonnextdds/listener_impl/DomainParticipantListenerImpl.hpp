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
#include "ndds/ndds_cpp.h"
#include "hmw/domain_participant.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"
#include "hmw/participant_monitor.h"
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"
#include "hmw_rticonnextdds/converter/GuidConverter.hpp"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"

class DomainParticipantListenerImpl : public DDSDomainParticipantListener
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

  virtual void on_publication_matched(DDSDataWriter *writer,
  const DDS_PublicationMatchedStatus &status) override;

  virtual void on_subscription_matched(DDSDataReader *reader,
  const DDS_SubscriptionMatchedStatus &status) override;

  virtual void on_inconsistent_topic(DDSTopic* topic, 
    const DDS_InconsistentTopicStatus& status) override;

  virtual void on_liveliness_lost(DDSDataWriter* writer, 
    const DDS_LivelinessLostStatus& status) override;
  
  virtual void on_offered_deadline_missed(DDSDataWriter* writer, 
    const DDS_OfferedDeadlineMissedStatus& status) override;

  virtual void on_offered_incompatible_qos(DDSDataWriter* writer, 
    const DDS_OfferedIncompatibleQosStatus &status) override;

  virtual void on_data_on_readers(DDSSubscriber* sub);

  virtual void on_sample_lost(DDSDataReader* reader,
        const DDS_SampleLostStatus& status) override;

  virtual void on_data_available(DDSDataReader* reader);

  virtual void on_sample_rejected(DDSDataReader* reader, 
        const DDS_SampleRejectedStatus& status) override;

  virtual void on_liveliness_changed(DDSDataReader* reader,
        const DDS_LivelinessChangedStatus& status) override;

  virtual void on_requested_deadline_missed(DDSDataReader* reader,
        const DDS_RequestedDeadlineMissedStatus& status) override;

  virtual void on_requested_incompatible_qos(DDSDataReader* reader,
        const DDS_RequestedIncompatibleQosStatus& status) override;

private:
    hmw_domain_participant_listener_callbacks_t callbacks_;

    hmw_participant_monitor_callback participant_monitor_callback_;
    // offer callback the ability to access external resources, like binding
    // parameters;
    void* participant_monitor_callback_data_;
    bool participant_monitor_callback_is_set_ = false;
};

#endif  // _HMW_RTICONNEXTDDS_DOMAINPARTICIPANT_LISTENER_IMPL_HPP_