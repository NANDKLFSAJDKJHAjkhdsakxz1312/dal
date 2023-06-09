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

#ifndef _HMW_RTICONNEXTDDS_STATUS_CONVERTER_HPP_
#define _HMW_RTICONNEXTDDS_STATUS_CONVERTER_HPP_

#include "ndds/dds_c/dds_c_domain.h"
#include "ndds/dds_c/dds_c_topic.h"
#include "ndds/dds_c/dds_c_subscription.h"
#include "ndds/dds_c/dds_c_publication.h"
#include "hmw/status.h"
#include "hmw/ret_type.h"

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
    ConvertInconsistentTopicStatusFromRtiddsToHmw(const DDS_InconsistentTopicStatus* r_status,
                                                   hmw_inconsistent_topic_status_t* h_status);

    hmw_ret_t ConvertSampleLostStatusFromRtiddsToHmw(const DDS_SampleLostStatus* r_status,
                                                      hmw_sample_lost_status_t* h_status);

    hmw_ret_t ConvertSampleRejectedStatusFromRtiddsToHmw(const DDS_SampleRejectedStatus* r_status,
                                                          hmw_sample_rejected_status_t* h_status);

    hmw_ret_t ConvertLivelinessLostStatusFromRtiddsToHmw(const DDS_LivelinessLostStatus* r_status,
                                                          hmw_liveliness_lost_status_t* h_status);

    hmw_ret_t
    ConvertLivelinessChangedStatusFromRtiddsToHmw(const DDS_LivelinessChangedStatus* r_status,
                                                   hmw_liveliness_changed_status_t* h_status);

    hmw_ret_t ConvertOfferedDeadlineMissedStatusFromRtiddsToHmw(
        const DDS_OfferedDeadlineMissedStatus* r_status, hmw_offered_deadline_missed_status_t* h_status);

    hmw_ret_t ConvertRequestedDeadlineMissedStatusFromRtiddsToHmw(
        const DDS_RequestedDeadlineMissedStatus* r_status,
        hmw_requested_deadline_missed_status_t* h_status);

    hmw_ret_t ConvertOfferedIncompatibleQosStatusFromRtiddsToHmw(
        const DDS_OfferedIncompatibleQosStatus* r_status,
        hmw_offered_incompatible_qos_status_t* h_status);

    hmw_ret_t ConvertRequestedIncompatibleQosStatusFromRtiddsToHmw(
        const DDS_RequestedIncompatibleQosStatus* r_status,
        hmw_requested_incompatible_qos_status_t* h_status);

    hmw_ret_t
    ConvertPublicationMatchedStatusFromRtiddsToHmw(const DDS_PublicationMatchedStatus* r_status,
                                                    hmw_publication_matched_status_t* h_status);

    hmw_ret_t
    ConvertSubscriptionMatchedStatusFromRtiddsToHmw(const DDS_SubscriptionMatchedStatus* r_status,
                                                     hmw_subscription_matched_status_t* h_status);
};

#endif  // _HMW_RTICONNEXTDDS_STATUS_CONVERTER_HPP_
