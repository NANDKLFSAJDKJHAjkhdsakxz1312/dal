/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include "hmw_fastdds/status_convert.h"

hmw_ret_t hmw_convert_inconsistent_topic_status_from_fastdds_to_hmw(
    const InconsistentTopicStatus * fstatus, hmw_inconsistent_topic_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_convert_sample_lost_status_from_fastdds_to_hmw(
    const SampleLostStatus * fstatus, hmw_sample_lost_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_convert_sample_rejected_status_from_fastdds_to_hmw(
    const SampleRejectedStatus * fstatus, hmw_sample_rejected_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    switch (fstatus->last_reason) {
        default:
        case NOT_REJECTED: hstatus->last_reason = HMW_NOT_REJECTED; break;
        case REJECTED_BY_INSTANCES_LIMIT:
            hstatus->last_reason =
                static_cast<hmw_sample_rejected_status_kind_t>(HMW_REJECTED_BY_INSTANCES_LIMIT);
            break;
        case REJECTED_BY_SAMPLES_LIMIT:
            hstatus->last_reason =
                static_cast<hmw_sample_rejected_status_kind_t>(HMW_REJECTED_BY_SAMPLES_LIMIT);
            break;
        case REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT:
            hstatus->last_reason =
                static_cast<hmw_sample_rejected_status_kind_t>
                    (HMW_REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT);
            break;

    }
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_convert_liveliness_lost_status_from_fastdds_to_hmw(
    const LivelinessLostStatus * fstatus, hmw_liveliness_lost_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_convert_liveliness_changed_status_from_fastdds_to_hmw(
    const LivelinessChangedStatus * fstatus, hmw_liveliness_changed_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->alive_count = fstatus->alive_count;
    hstatus->not_alive_count = fstatus->not_alive_count;
    hstatus->alive_count_change = fstatus->alive_count_change;
    hstatus->not_alive_count_change = fstatus->not_alive_count_change;
    // TODO: InstanceHandle_t
    // hstatus->last_publication_handle = 0;
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_convert_offered_deadline_missed_status_from_fastdds_to_hmw(
    const OfferedDeadlineMissedStatus * fstatus, hmw_offered_deadline_missed_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    // TODO: InstanceHandle_t
    // hstatus->last_instance_handle = 0;
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_convert_requested_deadline_missed_status_from_fastdds_to_hmw(
    const RequestedDeadlineMissedStatus * fstatus, hmw_requested_deadline_missed_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    // TODO: InstanceHandle_t
    // hstatus->last_instance_handle = 0;
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_convert_offered_incompatible_qos_status_from_fastdds_to_hmw(
    const OfferedIncompatibleQosStatus * fstatus, hmw_offered_incompatible_qos_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    hstatus->last_policy_id = static_cast<hmw_qos_policy_e>(fstatus->last_policy_id);
    // TODO: QosPolicyCountSeq
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_convert_requested_incompatible_qos_status_from_fastdds_to_hmw(
    const RequestedIncompatibleQosStatus * fstatus, hmw_requested_incompatible_qos_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    hstatus->last_policy_id = static_cast<hmw_qos_policy_e>(fstatus->last_policy_id);
    // TODO: QosPolicyCountSeq
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_convert_publication_matched_status_from_fastdds_to_hmw(
    const PublicationMatchedStatus * fstatus, hmw_publication_matched_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    hstatus->current_count = fstatus->current_count;
    hstatus->current_count_change = fstatus->current_count_change;
    // TODO: InstanceHandle_t
    // hstatus->last_subscription_handle = 0;
    return HMW_RETCODE_OK;
}

hmw_ret_t hmw_convert_subscription_matched_status_from_fastdds_to_hmw(
    const SubscriptionMatchedStatus * fstatus, hmw_subscription_matched_status_t * hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    hstatus->current_count = fstatus->current_count;
    hstatus->current_count_change = fstatus->current_count_change;
    // TODO: InstanceHandle_t
    // hstatus->last_publication_handle = 0;
    return HMW_RETCODE_OK;
}
