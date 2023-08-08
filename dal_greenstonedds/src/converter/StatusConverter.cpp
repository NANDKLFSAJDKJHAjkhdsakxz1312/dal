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

#include "dal_greenstonedds/converter/StatusConverter.hpp"

using namespace dds::core::status;
using namespace DDS;

StatusConverter* StatusConverter::singleton_ = nullptr;

StatusConverter::StatusConverter() {}

StatusConverter* StatusConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new StatusConverter();
    }
    return singleton_;
}

dal_ret_t StatusConverter::ConvertInconsistentTopicStatusFromGsddsToDal(
    const dds::core::status::InconsistentTopicStatus* fstatus,
    dal_inconsistent_topic_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count();
    hstatus->total_count_change = fstatus->total_count_change();
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertSampleLostStatusFromGsddsToDal(
    const dds::core::status::SampleLostStatus* fstatus, dal_sample_lost_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count();
    hstatus->total_count_change = fstatus->total_count_change();
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertSampleRejectedStatusFromGsddsToDal(
    const dds::core::status::SampleRejectedStatus* fstatus, dal_sample_rejected_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count();
    hstatus->total_count_change = fstatus->total_count_change();
    switch (fstatus->last_reason()) {
        default:
        case SampleRejectedStatusKind::NOT_REJECTED:
            hstatus->last_reason = DAL_NOT_REJECTED;
            break;
        case SampleRejectedStatusKind::REJECTED_BY_INSTANCES_LIMIT:
            hstatus->last_reason =
                static_cast<dal_sample_rejected_status_kind_t>(DAL_REJECTED_BY_INSTANCES_LIMIT);
            break;
        case SampleRejectedStatusKind::REJECTED_BY_SAMPLES_LIMIT:
            hstatus->last_reason =
                static_cast<dal_sample_rejected_status_kind_t>(DAL_REJECTED_BY_SAMPLES_LIMIT);
            break;
        case SampleRejectedStatusKind::REJECTED_BY_SAMPLES_PRE_INSTANCE_LIMIT:
            hstatus->last_reason = static_cast<dal_sample_rejected_status_kind_t>(
                DAL_REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT);
            break;
    }
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertLivelinessLostStatusFromGsddsToDal(
    const dds::core::status::LivelinessLostStatus* fstatus, dal_liveliness_lost_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count();
    hstatus->total_count_change = fstatus->total_count_change();
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertLivelinessChangedStatusFromGsddsToDal(
    const dds::core::status::LivelinessChangedStatus* fstatus,
    dal_liveliness_changed_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->alive_count = fstatus->alive_count();
    hstatus->not_alive_count = fstatus->not_alive_count();
    hstatus->alive_count_change = fstatus->alive_count_change();
    hstatus->not_alive_count_change = fstatus->not_alive_count_change();
    // TODO: InstanceHandle_t
    // hstatus->last_publication_handle = 0;
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertOfferedDeadlineMissedStatusFromGsddsToDal(
    const dds::core::status::OfferedDeadlineMissedStatus* fstatus,
    dal_offered_deadline_missed_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count();
    hstatus->total_count_change = fstatus->total_count_change();
    // TODO: InstanceHandle_t
    // hstatus->last_instance_handle = 0;
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertRequestedDeadlineMissedStatusFromGsddsToDal(
    const dds::core::status::RequestedDeadlineMissedStatus* fstatus,
    dal_requested_deadline_missed_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count();
    hstatus->total_count_change = fstatus->total_count_change();
    // TODO: InstanceHandle_t
    // hstatus->last_instance_handle = 0;
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertOfferedIncompatibleQosStatusFromGsddsToDal(
    const dds::core::status::OfferedIncompatibleQosStatus* fstatus,
    dal_offered_incompatible_qos_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count();
    hstatus->total_count_change = fstatus->total_count_change();
    hstatus->last_policy_id = static_cast<dal_qos_policy_e>(fstatus->last_policy_id());
    // TODO: QosPolicyCountSeq
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertRequestedIncompatibleQosStatusFromGsddsToDal(
    const dds::core::status::RequestedIncompatibleQosStatus* fstatus,
    dal_requested_incompatible_qos_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count();
    hstatus->total_count_change = fstatus->total_count_change();
    hstatus->last_policy_id = static_cast<dal_qos_policy_e>(fstatus->last_policy_id());
    // TODO: QosPolicyCountSeq
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertPublicationMatchedStatusFromGsddsToDal(
    const dds::core::status::PublicationMatchedStatus* fstatus,
    dal_publication_matched_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count();
    hstatus->total_count_change = fstatus->total_count_change();
    hstatus->current_count = fstatus->current_count();
    hstatus->current_count_change = fstatus->current_count_change();
    // TODO: InstanceHandle_t
    // hstatus->last_subscription_handle = 0;
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertSubscriptionMatchedStatusFromGsddsToDal(
    const dds::core::status::SubscriptionMatchedStatus* fstatus,
    dal_subscription_matched_status_t* hstatus)
{
    if (fstatus == nullptr || hstatus == nullptr) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    hstatus->total_count = fstatus->total_count();
    hstatus->total_count_change = fstatus->total_count_change();
    hstatus->current_count = fstatus->current_count();
    hstatus->current_count_change = fstatus->current_count_change();
    // TODO: InstanceHandle_t
    // hstatus->last_publication_handle = 0;
    return DAL_RETCODE_OK;
}
