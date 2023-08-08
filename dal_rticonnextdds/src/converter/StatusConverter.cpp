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

#include "dal_rticonnextdds/converter/StatusConverter.hpp"
#include "dal_rticonnextdds/converter/InstanceHandleConverter.hpp"

StatusConverter* StatusConverter::singleton_ = nullptr;

StatusConverter::StatusConverter() {}

StatusConverter* StatusConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new StatusConverter();
    }
    return singleton_;
}

dal_ret_t StatusConverter::ConvertInconsistentTopicStatusFromRtiddsToDal(
    const DDS_InconsistentTopicStatus* r_status, dal_inconsistent_topic_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    return DAL_RETCODE_OK;
}

dal_ret_t
StatusConverter::ConvertSampleLostStatusFromRtiddsToDal(const DDS_SampleLostStatus* r_status,
                                                         dal_sample_lost_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    return DAL_RETCODE_OK;
}

dal_ret_t
StatusConverter::ConvertSampleRejectedStatusFromRtiddsToDal(const DDS_SampleRejectedStatus* r_status,
                                                             dal_sample_rejected_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    switch (r_status->last_reason) {
        default:
        case DDS_NOT_REJECTED:
            h_status->last_reason = DAL_NOT_REJECTED;
            break;
        case DDS_REJECTED_BY_INSTANCES_LIMIT:
            h_status->last_reason =
                static_cast<dal_sample_rejected_status_kind_t>(DAL_REJECTED_BY_INSTANCES_LIMIT);
            break;
        case DDS_REJECTED_BY_SAMPLES_LIMIT:
            h_status->last_reason =
                static_cast<dal_sample_rejected_status_kind_t>(DAL_REJECTED_BY_SAMPLES_LIMIT);
            break;
        case DDS_REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT:
            h_status->last_reason = static_cast<dal_sample_rejected_status_kind_t>(
                DAL_REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT);
            break;
    }
    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToDal(
        &r_status->last_instance_handle, &h_status->last_instance_handle);
    return DAL_RETCODE_OK;
}

dal_ret_t
StatusConverter::ConvertLivelinessLostStatusFromRtiddsToDal(const DDS_LivelinessLostStatus* r_status,
                                                             dal_liveliness_lost_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertLivelinessChangedStatusFromRtiddsToDal(
    const DDS_LivelinessChangedStatus* r_status, dal_liveliness_changed_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->alive_count = r_status->alive_count;
    h_status->not_alive_count = r_status->not_alive_count;
    h_status->alive_count_change = r_status->alive_count_change;
    h_status->not_alive_count_change = r_status->not_alive_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToDal(
        &r_status->last_publication_handle, &h_status->last_publication_handle);
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertOfferedDeadlineMissedStatusFromRtiddsToDal(
    const DDS_OfferedDeadlineMissedStatus* r_status, dal_offered_deadline_missed_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToDal(
        &r_status->last_instance_handle, &h_status->last_instance_handle);
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertRequestedDeadlineMissedStatusFromRtiddsToDal(
    const DDS_RequestedDeadlineMissedStatus* r_status, dal_requested_deadline_missed_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToDal(
        &r_status->last_instance_handle, &h_status->last_instance_handle);
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertOfferedIncompatibleQosStatusFromRtiddsToDal(
    const DDS_OfferedIncompatibleQosStatus* r_status, dal_offered_incompatible_qos_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    h_status->last_policy_id = static_cast<dal_qos_policy_e>(r_status->last_policy_id);
    // TODO: QosPolicyCountSeq
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertRequestedIncompatibleQosStatusFromRtiddsToDal(
    const DDS_RequestedIncompatibleQosStatus* r_status, dal_requested_incompatible_qos_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    h_status->last_policy_id = static_cast<dal_qos_policy_e>(r_status->last_policy_id);
    // TODO: QosPolicyCountSeq
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertPublicationMatchedStatusFromRtiddsToDal(
    const DDS_PublicationMatchedStatus* r_status, dal_publication_matched_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    h_status->current_count = r_status->current_count;
    h_status->current_count_change = r_status->current_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToDal(
        &r_status->last_subscription_handle, &h_status->last_subscription_handle);
    
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertSubscriptionMatchedStatusFromRtiddsToDal(
    const DDS_SubscriptionMatchedStatus* r_status, dal_subscription_matched_status_t* h_status)
{
    if (r_status == nullptr || h_status == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    h_status->total_count = r_status->total_count;
    h_status->total_count_change = r_status->total_count_change;
    h_status->current_count = r_status->current_count;
    h_status->current_count_change = r_status->current_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromRtiddsToDal(
        &r_status->last_publication_handle, &h_status->last_publication_handle);

    return DAL_RETCODE_OK;
}
