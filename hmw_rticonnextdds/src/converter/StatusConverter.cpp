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

#include "hmw_rticonnextdds/converter/StatusConverter.hpp"
#include "hmw_rticonnextdds/converter/InstanceHandleConverter.hpp"

StatusConverter* StatusConverter::singleton_ = nullptr;

StatusConverter::StatusConverter() {}

StatusConverter* StatusConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new StatusConverter();
    }
    return singleton_;
}

hmw_ret_t StatusConverter::ConvertInconsistentTopicStatusFromRtiddsToHmw(
    const DDS_InconsistentTopicStatus* r_status, hmw_inconsistent_topic_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t
StatusConverter::ConvertSampleLostStatusFromRtiddsToHmw(const DDS_SampleLostStatus* r_status,
                                                         hmw_sample_lost_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t
StatusConverter::ConvertSampleRejectedStatusFromRtiddsToHmw(const DDS_SampleRejectedStatus* r_status,
                                                             hmw_sample_rejected_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    switch (r_status->last_reason) {
        default:
        case DDS_NOT_REJECTED:
            h_status->last_reason = HMW_NOT_REJECTED;
            break;
        case DDS_REJECTED_BY_INSTANCES_LIMIT:
            h_status->last_reason =
                static_cast<hmw_sample_rejected_status_kind_t>(HMW_REJECTED_BY_INSTANCES_LIMIT);
            break;
        case DDS_REJECTED_BY_SAMPLES_LIMIT:
            h_status->last_reason =
                static_cast<hmw_sample_rejected_status_kind_t>(HMW_REJECTED_BY_SAMPLES_LIMIT);
            break;
        case DDS_REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT:
            h_status->last_reason = static_cast<hmw_sample_rejected_status_kind_t>(
                HMW_REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT);
            break;
    }
    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToHmw(
        &r_status->last_instance_handle, &h_status->last_instance_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t
StatusConverter::ConvertLivelinessLostStatusFromRtiddsToHmw(const DDS_LivelinessLostStatus* r_status,
                                                             hmw_liveliness_lost_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertLivelinessChangedStatusFromRtiddsToHmw(
    const DDS_LivelinessChangedStatus* r_status, hmw_liveliness_changed_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->alive_count = r_status->alive_count;
    h_status->not_alive_count = r_status->not_alive_count;
    h_status->alive_count_change = r_status->alive_count_change;
    h_status->not_alive_count_change = r_status->not_alive_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToHmw(
        &r_status->last_publication_handle, &h_status->last_publication_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertOfferedDeadlineMissedStatusFromRtiddsToHmw(
    const DDS_OfferedDeadlineMissedStatus* r_status, hmw_offered_deadline_missed_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToHmw(
        &r_status->last_instance_handle, &h_status->last_instance_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertRequestedDeadlineMissedStatusFromRtiddsToHmw(
    const DDS_RequestedDeadlineMissedStatus* r_status, hmw_requested_deadline_missed_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToHmw(
        &r_status->last_instance_handle, &h_status->last_instance_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertOfferedIncompatibleQosStatusFromRtiddsToHmw(
    const DDS_OfferedIncompatibleQosStatus* r_status, hmw_offered_incompatible_qos_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    h_status->last_policy_id = static_cast<hmw_qos_policy_e>(r_status->last_policy_id);
    // TODO: QosPolicyCountSeq
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertRequestedIncompatibleQosStatusFromRtiddsToHmw(
    const DDS_RequestedIncompatibleQosStatus* r_status, hmw_requested_incompatible_qos_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    h_status->last_policy_id = static_cast<hmw_qos_policy_e>(r_status->last_policy_id);
    // TODO: QosPolicyCountSeq
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertPublicationMatchedStatusFromRtiddsToHmw(
    const DDS_PublicationMatchedStatus* r_status, hmw_publication_matched_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    h_status->current_count = r_status->current_count;
    h_status->current_count_change = r_status->current_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToHmw(
        &r_status->last_subscription_handle, &h_status->last_subscription_handle);
    
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertSubscriptionMatchedStatusFromRtiddsToHmw(
    const DDS_SubscriptionMatchedStatus* r_status, hmw_subscription_matched_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    h_status->current_count = r_status->current_count;
    h_status->current_count_change = r_status->current_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToHmw(
        &r_status->last_publication_handle, &h_status->last_publication_handle);

    return HMW_RETCODE_OK;
}
