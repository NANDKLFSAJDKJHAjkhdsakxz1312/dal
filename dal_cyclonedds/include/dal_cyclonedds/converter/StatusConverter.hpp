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

#ifndef _DAL_CYCLONEDDS_STATUS_CONVERTER_HPP_
#define _DAL_CYCLONEDDS_STATUS_CONVERTER_HPP_

#include "dds/dds.h"
#include "dal/status.h"
#include "dal/ret_type.h"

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
    ConvertInconsistentTopicStatusFromCycloneddsToDal(const dds_inconsistent_topic_status_t* c_status,
                                                   dal_inconsistent_topic_status_t* h_status);

    dal_ret_t ConvertSampleLostStatusFromCycloneddsToDal(const dds_sample_lost_status_t* c_status,
                                                      dal_sample_lost_status_t* h_status);

    dal_ret_t ConvertSampleRejectedStatusFromCycloneddsToDal(const dds_sample_rejected_status_t* c_status,
                                                          dal_sample_rejected_status_t* h_status);

    dal_ret_t ConvertLivelinessLostStatusFromCycloneddsToDal(const dds_liveliness_lost_status_t* c_status,
                                                          dal_liveliness_lost_status_t* h_status);

    dal_ret_t
    ConvertLivelinessChangedStatusFromCycloneddsToDal(const dds_liveliness_changed_status_t* c_status,
                                                   dal_liveliness_changed_status_t* h_status);

    dal_ret_t ConvertOfferedDeadlineMissedStatusFromCycloneddsToDal(
        const dds_offered_deadline_missed_status_t* c_status, dal_offered_deadline_missed_status_t* h_status);

    dal_ret_t ConvertRequestedDeadlineMissedStatusFromCycloneddsToDal(
        const dds_requested_deadline_missed_status_t* c_status,
        dal_requested_deadline_missed_status_t* h_status);

    dal_ret_t ConvertOfferedIncompatibleQosStatusFromCycloneddsToDal(
        const dds_offered_incompatible_qos_status_t* c_status,
        dal_offered_incompatible_qos_status_t* h_status);

    dal_ret_t ConvertRequestedIncompatibleQosStatusFromCycloneddsToDal(
        const dds_requested_incompatible_qos_status_t* c_status,
        dal_requested_incompatible_qos_status_t* h_status);

    dal_ret_t
    ConvertPublicationMatchedStatusFromCycloneddsToDal(const dds_publication_matched_status_t* c_status,
                                                    dal_publication_matched_status_t* h_status);

    dal_ret_t
    ConvertSubscriptionMatchedStatusFromCycloneddsToDal(const dds_subscription_matched_status_t* c_status,
                                                     dal_subscription_matched_status_t* h_status);
};

#endif  // _DAL_CYCLONEDDS_STATUS_CONVERTER_HPP_
