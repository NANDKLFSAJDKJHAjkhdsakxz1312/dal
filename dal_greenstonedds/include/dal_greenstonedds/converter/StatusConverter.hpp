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

#ifndef _STATUS_CONVERTER_HPP_
#define _STATUS_CONVERTER_HPP_

#include "dal/status.h"
#include "dal/ret_type.h"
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

    dal_ret_t ConvertInconsistentTopicStatusFromGsddsToDal(
        const dds::core::status::InconsistentTopicStatus* fstatus,
        dal_inconsistent_topic_status_t* hstatus);

    dal_ret_t
    ConvertSampleLostStatusFromGsddsToDal(const dds::core::status::SampleLostStatus* fstatus,
                                          dal_sample_lost_status_t* hstatus);

    dal_ret_t ConvertSampleRejectedStatusFromGsddsToDal(
        const dds::core::status::SampleRejectedStatus* fstatus,
        dal_sample_rejected_status_t* hstatus);

    dal_ret_t ConvertLivelinessLostStatusFromGsddsToDal(
        const dds::core::status::LivelinessLostStatus* fstatus,
        dal_liveliness_lost_status_t* hstatus);

    dal_ret_t ConvertLivelinessChangedStatusFromGsddsToDal(
        const dds::core::status::LivelinessChangedStatus* fstatus,
        dal_liveliness_changed_status_t* hstatus);

    dal_ret_t ConvertOfferedDeadlineMissedStatusFromGsddsToDal(
        const dds::core::status::OfferedDeadlineMissedStatus* fstatus,
        dal_offered_deadline_missed_status_t* hstatus);

    dal_ret_t ConvertRequestedDeadlineMissedStatusFromGsddsToDal(
        const dds::core::status::RequestedDeadlineMissedStatus* fstatus,
        dal_requested_deadline_missed_status_t* hstatus);

    dal_ret_t ConvertOfferedIncompatibleQosStatusFromGsddsToDal(
        const dds::core::status::OfferedIncompatibleQosStatus* fstatus,
        dal_offered_incompatible_qos_status_t* hstatus);

    dal_ret_t ConvertRequestedIncompatibleQosStatusFromGsddsToDal(
        const dds::core::status::RequestedIncompatibleQosStatus* fstatus,
        dal_requested_incompatible_qos_status_t* hstatus);

    dal_ret_t ConvertPublicationMatchedStatusFromGsddsToDal(
        const dds::core::status::PublicationMatchedStatus* fstatus,
        dal_publication_matched_status_t* hstatus);

    dal_ret_t ConvertSubscriptionMatchedStatusFromGsddsToDal(
        const dds::core::status::SubscriptionMatchedStatus* fstatus,
        dal_subscription_matched_status_t* hstatus);
};

#endif  // _STATUS_CONVERTER_HPP_
