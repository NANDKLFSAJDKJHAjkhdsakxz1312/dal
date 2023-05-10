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

#ifndef _HMW_CYCLONEDDS_STATUS_CONVERTER_HPP_
#define _HMW_CYCLONEDDS_STATUS_CONVERTER_HPP_

#include "cyclonedds/dds/dds.h"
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
    ConvertInconsistentTopicStatusFromCycloneddsToHmw(const dds_inconsistent_topic_status_t* c_status,
                                                   hmw_inconsistent_topic_status_t* h_status);

    hmw_ret_t ConvertSampleLostStatusFromCycloneddsToHmw(const dds_sample_lost_status_t* c_status,
                                                      hmw_sample_lost_status_t* h_status);

    hmw_ret_t ConvertSampleRejectedStatusFromCycloneddsToHmw(const dds_sample_rejected_status_t* c_status,
                                                          hmw_sample_rejected_status_t* h_status);

    hmw_ret_t ConvertLivelinessLostStatusFromCycloneddsToHmw(const dds_liveliness_lost_status_t* c_status,
                                                          hmw_liveliness_lost_status_t* h_status);

    hmw_ret_t
    ConvertLivelinessChangedStatusFromCycloneddsToHmw(const dds_liveliness_changed_status_t* c_status,
                                                   hmw_liveliness_changed_status_t* h_status);

    hmw_ret_t ConvertOfferedDeadlineMissedStatusFromCycloneddsToHmw(
        const dds_offered_deadline_missed_status_t* c_status, hmw_offered_deadline_missed_status_t* h_status);

    hmw_ret_t ConvertRequestedDeadlineMissedStatusFromCycloneddsToHmw(
        const dds_requested_deadline_missed_status_t* c_status,
        hmw_requested_deadline_missed_status_t* h_status);

    hmw_ret_t ConvertOfferedIncompatibleQosStatusFromCycloneddsToHmw(
        const dds_offered_incompatible_qos_status_t* c_status,
        hmw_offered_incompatible_qos_status_t* h_status);

    hmw_ret_t ConvertRequestedIncompatibleQosStatusFromCycloneddsToHmw(
        const dds_requested_incompatible_qos_status_t* c_status,
        hmw_requested_incompatible_qos_status_t* h_status);

    hmw_ret_t
    ConvertPublicationMatchedStatusFromCycloneddsToHmw(const dds_publication_matched_status_t* c_status,
                                                    hmw_publication_matched_status_t* h_status);

    hmw_ret_t
    ConvertSubscriptionMatchedStatusFromCycloneddsToHmw(const dds_subscription_matched_status_t* c_status,
                                                     hmw_subscription_matched_status_t* h_status);
};

#endif  // _HMW_CYCLONEDDS_STATUS_CONVERTER_HPP_
