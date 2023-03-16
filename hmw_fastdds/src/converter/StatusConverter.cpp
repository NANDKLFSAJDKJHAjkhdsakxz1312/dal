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

#include "hmw_fastdds/converter/StatusConverter.hpp"
#include "hmw_fastdds/converter/InstanceHandleConverter.hpp"

StatusConverter* StatusConverter::singleton_ = nullptr;

StatusConverter::StatusConverter() {}

StatusConverter* StatusConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new StatusConverter();
    }
    return singleton_;
}

hmw_ret_t StatusConverter::ConvertInconsistentTopicStatusFromFastddsToHmw(
    const InconsistentTopicStatus* fstatus,
    hmw_inconsistent_topic_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertSampleLostStatusFromFastddsToHmw(
    const SampleLostStatus* fstatus, hmw_sample_lost_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertSampleRejectedStatusFromFastddsToHmw(
    const SampleRejectedStatus* fstatus, hmw_sample_rejected_status_t* hstatus)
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
                static_cast<hmw_sample_rejected_status_kind_t>(
                    HMW_REJECTED_BY_INSTANCES_LIMIT);
            break;
        case REJECTED_BY_SAMPLES_LIMIT:
            hstatus->last_reason =
                static_cast<hmw_sample_rejected_status_kind_t>(
                    HMW_REJECTED_BY_SAMPLES_LIMIT);
            break;
        case REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT:
            hstatus->last_reason =
                static_cast<hmw_sample_rejected_status_kind_t>(
                    HMW_REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT);
            break;
    }
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertLivelinessLostStatusFromFastddsToHmw(
    const LivelinessLostStatus* fstatus, hmw_liveliness_lost_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertLivelinessChangedStatusFromFastddsToHmw(
    const LivelinessChangedStatus* fstatus,
    hmw_liveliness_changed_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->alive_count = fstatus->alive_count;
    hstatus->not_alive_count = fstatus->not_alive_count;
    hstatus->alive_count_change = fstatus->alive_count_change;
    hstatus->not_alive_count_change = fstatus->not_alive_count_change;

    InstanceHandleConverter::GetInstance()
        ->ConvertInstanceHandleFromFastddsToHmw(
            &fstatus->last_publication_handle,
            &hstatus->last_publication_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertOfferedDeadlineMissedStatusFromFastddsToHmw(
    const OfferedDeadlineMissedStatus* fstatus,
    hmw_offered_deadline_missed_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;

    InstanceHandleConverter::GetInstance()
        ->ConvertInstanceHandleFromFastddsToHmw(&fstatus->last_instance_handle,
                                                &hstatus->last_instance_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertRequestedDeadlineMissedStatusFromFastddsToHmw(
    const RequestedDeadlineMissedStatus* fstatus,
    hmw_requested_deadline_missed_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;

    InstanceHandleConverter::GetInstance()
        ->ConvertInstanceHandleFromFastddsToHmw(&fstatus->last_instance_handle,
                                                &hstatus->last_instance_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertOfferedIncompatibleQosStatusFromFastddsToHmw(
    const OfferedIncompatibleQosStatus* fstatus,
    hmw_offered_incompatible_qos_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    hstatus->last_policy_id =
        static_cast<hmw_qos_policy_e>(fstatus->last_policy_id);
    // TODO: QosPolicyCountSeq
    return HMW_RETCODE_OK;
}

hmw_ret_t
StatusConverter::ConvertRequestedIncompatibleQosStatusFromFastddsToHmw(
    const RequestedIncompatibleQosStatus* fstatus,
    hmw_requested_incompatible_qos_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    hstatus->last_policy_id =
        static_cast<hmw_qos_policy_e>(fstatus->last_policy_id);
    // TODO: QosPolicyCountSeq
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertPublicationMatchedStatusFromFastddsToHmw(
    const PublicationMatchedStatus* fstatus,
    hmw_publication_matched_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    hstatus->current_count = fstatus->current_count;
    hstatus->current_count_change = fstatus->current_count_change;

    InstanceHandleConverter::GetInstance()
        ->ConvertInstanceHandleFromFastddsToHmw(
            &fstatus->last_subscription_handle,
            &hstatus->last_subscription_handle);
    return HMW_RETCODE_OK;
}

hmw_ret_t StatusConverter::ConvertSubscriptionMatchedStatusFromFastddsToHmw(
    const SubscriptionMatchedStatus* fstatus,
    hmw_subscription_matched_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return HMW_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count;
    hstatus->total_count_change = fstatus->total_count_change;
    hstatus->current_count = fstatus->current_count;
    hstatus->current_count_change = fstatus->current_count_change;

    InstanceHandleConverter::GetInstance()
        ->ConvertInstanceHandleFromFastddsToHmw(
            &fstatus->last_publication_handle,
            &hstatus->last_publication_handle);
    // hstatus->last_publication_handle = 0;
    return HMW_RETCODE_OK;
}
