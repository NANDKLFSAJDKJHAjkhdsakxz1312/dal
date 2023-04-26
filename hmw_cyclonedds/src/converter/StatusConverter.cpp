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

#include "hmw_cyclonedds/converter/StatusConverter.hpp"
#include "hmw_cyclonedds/converter/InstanceHandleConverter.hpp"

StatusConverter* StatusConverter::singleton_ = nullptr;

StatusConverter::StatusConverter() {}

StatusConverter* StatusConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new StatusConverter();
    }
    return singleton_;
}

hmw_ret_t StatusConverter::ConvertInconsistentTopicStatusFromCycloneddsToHmw(
    const dds_inconsistent_topic_status_t* c_status, hmw_inconsistent_topic_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = c_status->total_count;
    h_status->total_count_change = c_status->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t
StatusConverter::ConvertSampleLostStatusFromCycloneddsToHmw(const dds_sample_lost_status_t* c_status,
                                                         hmw_sample_lost_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = c_status->total_count;
    h_status->total_count_change = c_status->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t
StatusConverter::ConvertSampleRejectedStatusFromCycloneddsToHmw(const dds_sample_rejected_status_t* c_status,
                                                             hmw_sample_rejected_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = c_status->total_count;
    h_status->total_count_change = c_status->total_count_change;
    switch (c_status->last_reason) {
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
    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToHmw(
        &c_status->last_instance_handle, &h_status->last_instance_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t
StatusConverter::ConvertLivelinessLostStatusFromCycloneddsToHmw(const dds_liveliness_lost_status_t* c_status,
                                                             hmw_liveliness_lost_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = c_status->total_count;
    h_status->total_count_change = c_status->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertLivelinessChangedStatusFromCycloneddsToHmw(
    const dds_liveliness_changed_status_t* c_status, hmw_liveliness_changed_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->alive_count = c_status->alive_count;
    h_status->not_alive_count = c_status->not_alive_count;
    h_status->alive_count_change = c_status->alive_count_change;
    h_status->not_alive_count_change = c_status->not_alive_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToHmw(
        &c_status->last_publication_handle, &h_status->last_publication_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertOfferedDeadlineMissedStatusFromCycloneddsToHmw(
    const dds_offered_deadline_missed_status_t* c_status, hmw_offered_deadline_missed_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = c_status->total_count;
    h_status->total_count_change = c_status->total_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToHmw(
        &c_status->last_instance_handle, &h_status->last_instance_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertRequestedDeadlineMissedStatusFromCycloneddsToHmw(
    const dds_requested_deadline_missed_status_t* c_status, hmw_requested_deadline_missed_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = c_status->total_count;
    h_status->total_count_change = c_status->total_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToHmw(
        &c_status->last_instance_handle, &h_status->last_instance_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertOfferedIncompatibleQosStatusFromCycloneddsToHmw(
    const dds_offered_incompatible_qos_status_t* c_status, hmw_offered_incompatible_qos_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = c_status->total_count;
    h_status->total_count_change = c_status->total_count_change;
    h_status->last_policy_id = static_cast<hmw_qos_policy_e>(c_status->last_policy_id);
    // TODO: QosPolicyCountSeq
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertRequestedIncompatibleQosStatusFromCycloneddsToHmw(
    const dds_requested_incompatible_qos_status_t* c_status, hmw_requested_incompatible_qos_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = c_status->total_count;
    h_status->total_count_change = c_status->total_count_change;
    h_status->last_policy_id = static_cast<hmw_qos_policy_e>(c_status->last_policy_id);
    // TODO: QosPolicyCountSeq
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertPublicationMatchedStatusFromCycloneddsToHmw(
    const dds_publication_matched_status_t* c_status, hmw_publication_matched_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = c_status->total_count;
    h_status->total_count_change = c_status->total_count_change;
    h_status->current_count = c_status->current_count;
    h_status->current_count_change = c_status->current_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToHmw(
        &c_status->last_subscription_handle, &h_status->last_subscription_handle);
    
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertSubscriptionMatchedStatusFromCycloneddsToHmw(
    const dds_subscription_matched_status_t* c_status, hmw_subscription_matched_status_t* h_status)
{
    if (c_status == nullptr || h_status == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = c_status->total_count;
    h_status->total_count_change = c_status->total_count_change;
    h_status->current_count = c_status->current_count;
    h_status->current_count_change = c_status->current_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromCycloneddsToHmw(
        &c_status->last_publication_handle, &h_status->last_publication_handle);

    return HMW_RETCODE_OK;
}
