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

#ifndef _STATUS_CONVERTER_HPP_
#define _STATUS_CONVERTER_HPP_

#include "hmw/status.h"
#include "hmw/ret_type.h"
#include <greenstoneDDS/dcps/core/Status.h>
#include <greenstoneDDS/dcps/qos/QosPolicy.h>
#include <greenstoneDDS/dcps/dds_base_type.h>

class StatusConverter
{
protected:
    StatusConverter();
    static StatusConverter* singleton_;

public:
    StatusConverter(StatusConverter& other) = delete;
    void operator=(const StatusConverter&) = delete;
    static StatusConverter* GetInstance();

    hmw_ret_t ConvertInconsistentTopicStatusFromGsddsToHmw(
        const dds::core::status::InconsistentTopicStatus* fstatus,
        hmw_inconsistent_topic_status_t* hstatus);

    hmw_ret_t
    ConvertSampleLostStatusFromGsddsToHmw(const dds::core::status::SampleLostStatus* fstatus,
                                            hmw_sample_lost_status_t* hstatus);

    hmw_ret_t ConvertSampleRejectedStatusFromGsddsToHmw(
        const dds::core::status::SampleRejectedStatus* fstatus,
        hmw_sample_rejected_status_t* hstatus);

    hmw_ret_t ConvertLivelinessLostStatusFromGsddsToHmw(
        const dds::core::status::LivelinessLostStatus* fstatus,
        hmw_liveliness_lost_status_t* hstatus);

    hmw_ret_t ConvertLivelinessChangedStatusFromGsddsToHmw(
        const dds::core::status::LivelinessChangedStatus* fstatus,
        hmw_liveliness_changed_status_t* hstatus);

    hmw_ret_t ConvertOfferedDeadlineMissedStatusFromGsddsToHmw(
        const dds::core::status::OfferedDeadlineMissedStatus* fstatus,
        hmw_offered_deadline_missed_status_t* hstatus);

    hmw_ret_t ConvertRequestedDeadlineMissedStatusFromGsddsToHmw(
        const dds::core::status::RequestedDeadlineMissedStatus* fstatus,
        hmw_requested_deadline_missed_status_t* hstatus);

    hmw_ret_t ConvertOfferedIncompatibleQosStatusFromGsddsToHmw(
        const dds::core::status::OfferedIncompatibleQosStatus* fstatus,
        hmw_offered_incompatible_qos_status_t* hstatus);

    hmw_ret_t ConvertRequestedIncompatibleQosStatusFromGsddsToHmw(
        const dds::core::status::RequestedIncompatibleQosStatus* fstatus,
        hmw_requested_incompatible_qos_status_t* hstatus);

    hmw_ret_t ConvertPublicationMatchedStatusFromGsddsToHmw(
        const dds::core::status::PublicationMatchedStatus* fstatus,
        hmw_publication_matched_status_t* hstatus);

    hmw_ret_t ConvertSubscriptionMatchedStatusFromGsddsToHmw(
        const dds::core::status::SubscriptionMatchedStatus* fstatus,
        hmw_subscription_matched_status_t* hstatus);
};

#endif  // _STATUS_CONVERTER_HPP_
