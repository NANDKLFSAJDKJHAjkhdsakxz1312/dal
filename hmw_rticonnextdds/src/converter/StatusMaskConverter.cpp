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

#include "hmw_rticonnextdds/converter/StatusMaskConverter.hpp"

StatusMaskConverter* StatusMaskConverter::singleton_ = nullptr;

StatusMaskConverter::StatusMaskConverter() {}

StatusMaskConverter* StatusMaskConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new StatusMaskConverter();
    }
    return singleton_;
}

hmw_ret_t StatusMaskConverter::ConvertStatusMaskFromHmwToRtidds(hmw_status_mask_t h_mask,
                                                                DDS_StatusMask* r_mask)
{
    *r_mask = 0;
    uint32_t dds_all_mask = DDS_INCONSISTENT_TOPIC_STATUS | DDS_PUBLICATION_MATCHED_STATUS |
                            DDS_LIVELINESS_LOST_STATUS | DDS_OFFERED_DEADLINE_MISSED_STATUS |
                            DDS_OFFERED_INCOMPATIBLE_QOS_STATUS | DDS_SUBSCRIPTION_MATCHED_STATUS |
                            DDS_DATA_ON_READERS_STATUS | DDS_SAMPLE_LOST_STATUS |
                            DDS_DATA_AVAILABLE_STATUS | DDS_SAMPLE_REJECTED_STATUS |
                            DDS_LIVELINESS_CHANGED_STATUS | DDS_REQUESTED_DEADLINE_MISSED_STATUS |
                            DDS_REQUESTED_INCOMPATIBLE_QOS_STATUS;

    if (h_mask == HMW_ANY_STATUS) {
        *r_mask = dds_all_mask;
        return HMW_RETCODE_OK;
    }

    if (h_mask & HMW_INCONSISTENT_TOPIC_STATUS) {
        *r_mask |= DDS_INCONSISTENT_TOPIC_STATUS;
    }
    if (h_mask & HMW_OFFERED_DEADLINE_MISSED_STATUS) {
        *r_mask |= DDS_OFFERED_DEADLINE_MISSED_STATUS;
    }
    if (h_mask & HMW_REQUESTED_DEADLINE_MISSED_STATUS) {
        *r_mask |= DDS_REQUESTED_DEADLINE_MISSED_STATUS;
    }
    if (h_mask & HMW_OFFERED_INCOMPATIBLE_QOS_STATUS) {
        *r_mask |= DDS_OFFERED_INCOMPATIBLE_QOS_STATUS;
    }
    if (h_mask & HMW_REQUESTED_INCOMPATIBLE_QOS_STATUS) {
        *r_mask |= DDS_REQUESTED_INCOMPATIBLE_QOS_STATUS;
    }
    if (h_mask & HMW_SAMPLE_LOST_STATUS) {
        *r_mask |= DDS_SAMPLE_LOST_STATUS;
    }
    if (h_mask & HMW_SAMPLE_REJECTED_STATUS) {
        *r_mask |= DDS_SAMPLE_REJECTED_STATUS;
    }
    if (h_mask & HMW_DATA_ON_READERS_STATUS) {
        *r_mask |= DDS_DATA_ON_READERS_STATUS;
    }
    if (h_mask & HMW_DATA_AVAILABLE_STATUS) {
        *r_mask |= DDS_DATA_AVAILABLE_STATUS;
    }
    if (h_mask & HMW_LIVELINESS_LOST_STATUS) {
        *r_mask |= DDS_LIVELINESS_LOST_STATUS;
    }
    if (h_mask & HMW_LIVELINESS_CHANGED_STATUS) {
        *r_mask |= DDS_LIVELINESS_CHANGED_STATUS;
    }
    if (h_mask & HMW_PUBLICATION_MATCHED_STATUS) {
        *r_mask |= DDS_PUBLICATION_MATCHED_STATUS;
    }
    if (h_mask & HMW_SUBSCRIPTION_MATCHED_STATUS) {
        *r_mask |= DDS_SUBSCRIPTION_MATCHED_STATUS;
    }

    return HMW_RETCODE_OK;
}