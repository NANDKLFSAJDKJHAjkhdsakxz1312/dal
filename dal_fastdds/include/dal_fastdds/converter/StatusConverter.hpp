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

#ifndef _DAL_FASTDDS_STATUS_CONVERTER_HPP_
#define _DAL_FASTDDS_STATUS_CONVERTER_HPP_

#include "dal/status.h"
#include "dal/ret_type.h"
#include <fastdds/dds/core/status/BaseStatus.hpp>
#include <fastdds/dds/core/status/SubscriptionMatchedStatus.hpp>
#include <fastdds/dds/core/status/PublicationMatchedStatus.hpp>
#include <fastdds/dds/core/status/DeadlineMissedStatus.hpp>
#include <fastdds/dds/core/status/IncompatibleQosStatus.hpp>
#include <fastdds/dds/core/status/LivelinessChangedStatus.hpp>
#include <fastdds/dds/core/status/LivelinessChangedStatus.hpp>
#include <fastdds/dds/core/status/SampleRejectedStatus.hpp>

using namespace eprosima::fastdds::dds;

class StatusConverter
{
protected:
    StatusConverter();
    static StatusConverter* singleton_;

public:
    StatusConverter(StatusConverter& other) = delete;
    void operator=(const StatusConverter&) = delete;
    static StatusConverter* GetInstance();

    dal_ret_t
    ConvertInconsistentTopicStatusFromFastddsToDal(const InconsistentTopicStatus* fstatus,
                                                   dal_inconsistent_topic_status_t* hstatus);

    dal_ret_t ConvertSampleLostStatusFromFastddsToDal(const SampleLostStatus* fstatus,
                                                      dal_sample_lost_status_t* hstatus);

    dal_ret_t ConvertSampleRejectedStatusFromFastddsToDal(const SampleRejectedStatus* fstatus,
                                                          dal_sample_rejected_status_t* hstatus);

    dal_ret_t ConvertLivelinessLostStatusFromFastddsToDal(const LivelinessLostStatus* fstatus,
                                                          dal_liveliness_lost_status_t* hstatus);

    dal_ret_t
    ConvertLivelinessChangedStatusFromFastddsToDal(const LivelinessChangedStatus* fstatus,
                                                   dal_liveliness_changed_status_t* hstatus);

    dal_ret_t ConvertOfferedDeadlineMissedStatusFromFastddsToDal(
        const OfferedDeadlineMissedStatus* fstatus, dal_offered_deadline_missed_status_t* hstatus);

    dal_ret_t ConvertRequestedDeadlineMissedStatusFromFastddsToDal(
        const RequestedDeadlineMissedStatus* fstatus,
        dal_requested_deadline_missed_status_t* hstatus);

    dal_ret_t ConvertOfferedIncompatibleQosStatusFromFastddsToDal(
        const OfferedIncompatibleQosStatus* fstatus,
        dal_offered_incompatible_qos_status_t* hstatus);

    dal_ret_t ConvertRequestedIncompatibleQosStatusFromFastddsToDal(
        const RequestedIncompatibleQosStatus* fstatus,
        dal_requested_incompatible_qos_status_t* hstatus);

    dal_ret_t
    ConvertPublicationMatchedStatusFromFastddsToDal(const PublicationMatchedStatus* fstatus,
                                                    dal_publication_matched_status_t* hstatus);

    dal_ret_t
    ConvertSubscriptionMatchedStatusFromFastddsToDal(const SubscriptionMatchedStatus* fstatus,
                                                     dal_subscription_matched_status_t* hstatus);
};

#endif  // _DAL_FASTDDS_STATUS_CONVERTER_HPP_
