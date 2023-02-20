/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#ifndef __STATUS_CONVERT_H__
#define __STATUS_CONVERT_H__

#include "hmw/status.h"
#include "hmw/ret_type.h"

#include <fastdds/dds/core/status/BaseStatus.hpp>
#include <fastdds/dds/core/status/SubscriptionMatchedStatus.hpp>
#include <fastdds/dds/core/status/PublicationMatchedStatus.hpp>
#include <fastdds/dds/core/status/DeadlineMissedStatus.hpp>
#include <fastdds/dds/core/status/IncompatibleQosStatus.hpp>
#include <fastdds/dds/core/status/LivelinessChangedStatus.hpp>
#include <fastdds/dds/core/status/LivelinessChangedStatus.hpp>
#include <fastdds/dds/core/status/SampleRejectedStatus.hpp>

using namespace eprosima::fastdds::dds;

hmw_ret_t hmw_convert_inconsistent_topic_status_from_fastdds_to_hmw(
    const InconsistentTopicStatus * fstatus, hmw_inconsistent_topic_status_t * hstatus);

hmw_ret_t hmw_convert_sample_lost_status_from_fastdds_to_hmw(
    const SampleLostStatus * fstatus, hmw_sample_lost_status_t * hstatus);

hmw_ret_t hmw_convert_sample_rejected_status_from_fastdds_to_hmw(
    const SampleRejectedStatus * fstatus, hmw_sample_rejected_status_t * hstatus);

hmw_ret_t hmw_convert_liveliness_lost_status_from_fastdds_to_hmw(
    const LivelinessLostStatus * fstatus, hmw_liveliness_lost_status_t * hstatus);

hmw_ret_t hmw_convert_liveliness_changed_status_from_fastdds_to_hmw(
    const LivelinessChangedStatus * fstatus, hmw_liveliness_changed_status_t * hstatus);

hmw_ret_t hmw_convert_offered_deadline_missed_status_from_fastdds_to_hmw(
    const  OfferedDeadlineMissedStatus * fstatus, hmw_offered_deadline_missed_status_t * hstatus);

hmw_ret_t hmw_convert_requested_deadline_missed_status_from_fastdds_to_hmw(
    const RequestedDeadlineMissedStatus * fstatus, hmw_requested_deadline_missed_status_t * hstatus);

hmw_ret_t hmw_convert_offered_incompatible_qos_status_from_fastdds_to_hmw(
    const OfferedIncompatibleQosStatus * fstatus, hmw_offered_incompatible_qos_status_t * hstatus);

hmw_ret_t hmw_convert_requested_incompatible_qos_status_from_fastdds_to_hmw(
    const RequestedIncompatibleQosStatus * fstatus, hmw_requested_incompatible_qos_status_t * hstatus);

hmw_ret_t hmw_convert_publication_matched_status_from_fastdds_to_hmw(
    const PublicationMatchedStatus * fstatus, hmw_publication_matched_status_t * hstatus);

hmw_ret_t hmw_convert_subscription_matched_status_from_fastdds_to_hmw(
    const SubscriptionMatchedStatus * fstatus, hmw_subscription_matched_status_t * hstatus);

#endif  // __STATUS_CONVERT_H__
