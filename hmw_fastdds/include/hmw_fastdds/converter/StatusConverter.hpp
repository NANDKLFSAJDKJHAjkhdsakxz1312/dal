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

#ifndef _HMW_FASTDDS_STATUS_CONVERTER_HPP_
#define _HMW_FASTDDS_STATUS_CONVERTER_HPP_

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

class StatusConverter
{
protected:
    StatusConverter();
    static StatusConverter* singleton_;

public:
    StatusConverter(StatusConverter& other) = delete;
    void operator=(const StatusConverter&) = delete;
    static StatusConverter* GetInstance();

    hmw_ret_t
    ConvertInconsistentTopicStatusFromFastddsToHmw(const InconsistentTopicStatus* fstatus,
                                                   hmw_inconsistent_topic_status_t* hstatus);

    hmw_ret_t ConvertSampleLostStatusFromFastddsToHmw(const SampleLostStatus* fstatus,
                                                      hmw_sample_lost_status_t* hstatus);

    hmw_ret_t ConvertSampleRejectedStatusFromFastddsToHmw(const SampleRejectedStatus* fstatus,
                                                          hmw_sample_rejected_status_t* hstatus);

    hmw_ret_t ConvertLivelinessLostStatusFromFastddsToHmw(const LivelinessLostStatus* fstatus,
                                                          hmw_liveliness_lost_status_t* hstatus);

    hmw_ret_t
    ConvertLivelinessChangedStatusFromFastddsToHmw(const LivelinessChangedStatus* fstatus,
                                                   hmw_liveliness_changed_status_t* hstatus);

    hmw_ret_t ConvertOfferedDeadlineMissedStatusFromFastddsToHmw(
        const OfferedDeadlineMissedStatus* fstatus, hmw_offered_deadline_missed_status_t* hstatus);

    hmw_ret_t ConvertRequestedDeadlineMissedStatusFromFastddsToHmw(
        const RequestedDeadlineMissedStatus* fstatus,
        hmw_requested_deadline_missed_status_t* hstatus);

    hmw_ret_t ConvertOfferedIncompatibleQosStatusFromFastddsToHmw(
        const OfferedIncompatibleQosStatus* fstatus,
        hmw_offered_incompatible_qos_status_t* hstatus);

    hmw_ret_t ConvertRequestedIncompatibleQosStatusFromFastddsToHmw(
        const RequestedIncompatibleQosStatus* fstatus,
        hmw_requested_incompatible_qos_status_t* hstatus);

    hmw_ret_t
    ConvertPublicationMatchedStatusFromFastddsToHmw(const PublicationMatchedStatus* fstatus,
                                                    hmw_publication_matched_status_t* hstatus);

    hmw_ret_t
    ConvertSubscriptionMatchedStatusFromFastddsToHmw(const SubscriptionMatchedStatus* fstatus,
                                                     hmw_subscription_matched_status_t* hstatus);
};

#endif  // _HMW_FASTDDS_STATUS_CONVERTER_HPP_
