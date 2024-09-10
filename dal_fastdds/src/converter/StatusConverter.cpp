/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "dal_fastdds/converter/StatusConverter.hpp"
#include "dal_fastdds/converter/InstanceHandleConverter.hpp"

StatusConverter* StatusConverter::singleton_ = nullptr;

StatusConverter::StatusConverter() {}

StatusConverter* StatusConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new StatusConverter();
    }
    return singleton_;
}

dal_ret_t StatusConverter::ConvertInconsistentTopicStatusFromFastddsToDal(
    const InconsistentTopicStatus* f_status, dal_inconsistent_topic_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->total_count = f_status->total_count;
    d_status->total_count_change = f_status->total_count_change;
    return DAL_RETCODE_OK;
}

dal_ret_t
StatusConverter::ConvertSampleLostStatusFromFastddsToDal(const SampleLostStatus* f_status,
                                                         dal_sample_lost_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->total_count = f_status->total_count;
    d_status->total_count_change = f_status->total_count_change;
    return DAL_RETCODE_OK;
}

dal_ret_t
StatusConverter::ConvertSampleRejectedStatusFromFastddsToDal(const SampleRejectedStatus* f_status,
                                                             dal_sample_rejected_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->total_count = f_status->total_count;
    d_status->total_count_change = f_status->total_count_change;
    switch (f_status->last_reason) {
        default:
        case NOT_REJECTED:
            d_status->last_reason = DAL_NOT_REJECTED;
            break;
        case REJECTED_BY_INSTANCES_LIMIT:
            d_status->last_reason =
                static_cast<dal_sample_rejected_status_kind_t>(DAL_REJECTED_BY_INSTANCES_LIMIT);
            break;
        case REJECTED_BY_SAMPLES_LIMIT:
            d_status->last_reason =
                static_cast<dal_sample_rejected_status_kind_t>(DAL_REJECTED_BY_SAMPLES_LIMIT);
            break;
        case REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT:
            d_status->last_reason = static_cast<dal_sample_rejected_status_kind_t>(
                DAL_REJECTED_BY_SAMPLES_PER_INSTANCE_LIMIT);
            break;
    }
    return DAL_RETCODE_OK;
}

dal_ret_t
StatusConverter::ConvertLivelinessLostStatusFromFastddsToDal(const LivelinessLostStatus* f_status,
                                                             dal_liveliness_lost_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->total_count = f_status->total_count;
    d_status->total_count_change = f_status->total_count_change;
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertLivelinessChangedStatusFromFastddsToDal(
    const LivelinessChangedStatus* f_status, dal_liveliness_changed_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->alive_count = f_status->alive_count;
    d_status->not_alive_count = f_status->not_alive_count;
    d_status->alive_count_change = f_status->alive_count_change;
    d_status->not_alive_count_change = f_status->not_alive_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromFastddsToDal(
        &f_status->last_publication_handle, &d_status->last_publication_handle);
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertOfferedDeadlineMissedStatusFromFastddsToDal(
    const OfferedDeadlineMissedStatus* f_status, dal_offered_deadline_missed_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->total_count = f_status->total_count;
    d_status->total_count_change = f_status->total_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromFastddsToDal(
        &f_status->last_instance_handle, &d_status->last_instance_handle);
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertRequestedDeadlineMissedStatusFromFastddsToDal(
    const RequestedDeadlineMissedStatus* f_status, dal_requested_deadline_missed_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->total_count = f_status->total_count;
    d_status->total_count_change = f_status->total_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromFastddsToDal(
        &f_status->last_instance_handle, &d_status->last_instance_handle);
    return DAL_RETCODE_OK;
}

static dal_qos_policy_e convertToDalQosPolicy(QosPolicyId_t policy)
{
    switch (policy) {
        case INVALID_QOS_POLICY_ID:
            return DAL_INVALID_QOS_POLICY_ID;
        case USERDATA_QOS_POLICY_ID:
            return DAL_USERDATA_QOS_POLICY_ID;
        case DURABILITY_QOS_POLICY_ID:
            return DAL_DURABILITY_QOS_POLICY_ID;
        case PRESENTATION_QOS_POLICY_ID:
            return DAL_PRESENTATION_QOS_POLICY_ID;
        case DEADLINE_QOS_POLICY_ID:
            return DAL_DEADLINE_QOS_POLICY_ID;
        case LATENCYBUDGET_QOS_POLICY_ID:
            return DAL_LATENCYBUDGET_QOS_POLICY_ID;
        case OWNERSHIP_QOS_POLICY_ID:
            return DAL_OWNERSHIP_QOS_POLICY_ID;
        case OWNERSHIPSTRENGTH_QOS_POLICY_ID:
            return DAL_OWNERSHIPSTRENGTH_QOS_POLICY_ID;
        case LIVELINESS_QOS_POLICY_ID:
            return DAL_LIVELINESS_QOS_POLICY_ID;
        case TIMEBASEDFILTER_QOS_POLICY_ID:
            return DAL_TIMEBASEDFILTER_QOS_POLICY_ID;
        case PARTITION_QOS_POLICY_ID:
            return DAL_PARTITION_QOS_POLICY_ID;
        case RELIABILITY_QOS_POLICY_ID:
            return DAL_RELIABILITY_QOS_POLICY_ID;
        case DESTINATIONORDER_QOS_POLICY_ID:
            return DAL_DESTINATIONORDER_QOS_POLICY_ID;
        case HISTORY_QOS_POLICY_ID:
            return DAL_HISTORY_QOS_POLICY_ID;
        case RESOURCELIMITS_QOS_POLICY_ID:
            return DAL_RESOURCELIMITS_QOS_POLICY_ID;
        case ENTITYFACTORY_QOS_POLICY_ID:
            return DAL_ENTITYFACTORY_QOS_POLICY_ID;
        case WRITERDATALIFECYCLE_QOS_POLICY_ID:
            return DAL_WRITERDATALIFECYCLE_QOS_POLICY_ID;
        case READERDATALIFECYCLE_QOS_POLICY_ID:
            return DAL_READERDATALIFECYCLE_QOS_POLICY_ID;
        case TOPICDATA_QOS_POLICY_ID:
            return DAL_TOPICDATA_QOS_POLICY_ID;
        case GROUPDATA_QOS_POLICY_ID:
            return DAL_GROUPDATA_QOS_POLICY_ID;
        case TRANSPORTPRIORITY_QOS_POLICY_ID:
            return DAL_TRANSPORTPRIORITY_QOS_POLICY_ID;
        case LIFESPAN_QOS_POLICY_ID:
            return DAL_LIFESPAN_QOS_POLICY_ID;
        case DURABILITYSERVICE_QOS_POLICY_ID:
            return DAL_DURABILITYSERVICE_QOS_POLICY_ID;
        default:
            return DAL_INVALID_QOS_POLICY_ID;
    }
}

dal_ret_t StatusConverter::ConvertOfferedIncompatibleQosStatusFromFastddsToDal(
    const OfferedIncompatibleQosStatus* f_status, dal_offered_incompatible_qos_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->total_count = f_status->total_count;
    d_status->total_count_change = f_status->total_count_change;
    d_status->last_policy_id = convertToDalQosPolicy(f_status->last_policy_id);
    // TODO: QosPolicyCountSeq
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertRequestedIncompatibleQosStatusFromFastddsToDal(
    const RequestedIncompatibleQosStatus* f_status,
    dal_requested_incompatible_qos_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->total_count = f_status->total_count;
    d_status->total_count_change = f_status->total_count_change;
    d_status->last_policy_id = convertToDalQosPolicy(f_status->last_policy_id);
    // TODO: QosPolicyCountSeq
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertPublicationMatchedStatusFromFastddsToDal(
    const PublicationMatchedStatus* f_status, dal_publication_matched_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->total_count = f_status->total_count;
    d_status->total_count_change = f_status->total_count_change;
    d_status->current_count = f_status->current_count;
    d_status->current_count_change = f_status->current_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromFastddsToDal(
        &f_status->last_subscription_handle, &d_status->last_subscription_handle);
    return DAL_RETCODE_OK;
}

dal_ret_t StatusConverter::ConvertSubscriptionMatchedStatusFromFastddsToDal(
    const SubscriptionMatchedStatus* f_status, dal_subscription_matched_status_t* d_status)
{
    if ((f_status == nullptr) || (d_status == nullptr)) {
        return DAL_RETCODE_BAD_PARAMETER;
    }

    d_status->total_count = f_status->total_count;
    d_status->total_count_change = f_status->total_count_change;
    d_status->current_count = f_status->current_count;
    d_status->current_count_change = f_status->current_count_change;

    InstanceHandleConverter::GetInstance()->ConvertInstanceHandleFromFastddsToDal(
        &f_status->last_publication_handle, &d_status->last_publication_handle);
    // d_status->last_publication_handle = 0;
    return DAL_RETCODE_OK;
}
