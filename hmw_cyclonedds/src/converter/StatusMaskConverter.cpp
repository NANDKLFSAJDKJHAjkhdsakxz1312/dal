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

#include "hmw_cyclonedds/converter/StatusMaskConverter.hpp"

StatusMaskConverter* StatusMaskConverter::singleton_ = nullptr;

StatusMaskConverter::StatusMaskConverter() {}

StatusMaskConverter* StatusMaskConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new StatusMaskConverter();
    }
    return singleton_;
}

void StatusMaskConverter::ConvertStatusMaskFromHmwToCyclonedds(hmw_status_mask_t h_mask,
                                                                    uint32_t* c_mask)
{
    if (h_mask == HMW_ANY_STATUS) {
        *c_mask = (uint32_t)HMW_ANY_STATUS;
        return;
    }

    if (h_mask & HMW_INCONSISTENT_TOPIC_STATUS) {
        *c_mask |= DDS_INCONSISTENT_TOPIC_STATUS;
    }
    if (h_mask & HMW_OFFERED_DEADLINE_MISSED_STATUS) {
        *c_mask |= DDS_OFFERED_DEADLINE_MISSED_STATUS;
    }
    if (h_mask & HMW_REQUESTED_DEADLINE_MISSED_STATUS) {
        *c_mask |= DDS_REQUESTED_DEADLINE_MISSED_STATUS;
    }
    if (h_mask & HMW_OFFERED_INCOMPATIBLE_QOS_STATUS) {
        *c_mask |= DDS_OFFERED_INCOMPATIBLE_QOS_STATUS;
    }
    if (h_mask & HMW_REQUESTED_INCOMPATIBLE_QOS_STATUS) {
        *c_mask |= DDS_REQUESTED_INCOMPATIBLE_QOS_STATUS;
    }
    if (h_mask & HMW_SAMPLE_LOST_STATUS) {
        *c_mask |= DDS_SAMPLE_LOST_STATUS;
    }
    if (h_mask & HMW_SAMPLE_REJECTED_STATUS) {
        *c_mask |= DDS_SAMPLE_REJECTED_STATUS;
    }
    if (h_mask & HMW_DATA_ON_READERS_STATUS) {
        *c_mask |= DDS_DATA_ON_READERS_STATUS;
    }
    if (h_mask & HMW_DATA_AVAILABLE_STATUS) {
        *c_mask |= DDS_DATA_AVAILABLE_STATUS;
    }
    if (h_mask & HMW_LIVELINESS_LOST_STATUS) {
        *c_mask |= DDS_LIVELINESS_LOST_STATUS;
    }
    if (h_mask & HMW_LIVELINESS_CHANGED_STATUS) {
        *c_mask |= DDS_LIVELINESS_CHANGED_STATUS;
    }
    if (h_mask & HMW_PUBLICATION_MATCHED_STATUS) {
        *c_mask |= DDS_PUBLICATION_MATCHED_STATUS;
    }
    if (h_mask & HMW_SUBSCRIPTION_MATCHED_STATUS) {
        *c_mask |= DDS_SUBSCRIPTION_MATCHED_STATUS;
    }
}

void StatusMaskConverter::FilterDomainParticipantStatusMask(uint32_t* c_mask)
{
    *c_mask &= CYCLONE_DOMAIN_PARTICIPANT_STATUS_MASK;
}

void StatusMaskConverter::FilterPublisherStatusMask(uint32_t* c_mask)
{
    *c_mask &= CYCLONE_PUBLISHER_STATUS_MASK;
}

void StatusMaskConverter::FilterSubscriberStatusMask(uint32_t* c_mask)
{
    *c_mask &= CYCLONE_SUBSCRIBER_STATUS_MASK;
}

void StatusMaskConverter::FilterTopicStatusMask(uint32_t* c_mask)
{
    *c_mask &= CYCLONE_TOPIC_STATUS_MASK;
}

void StatusMaskConverter::FilterDataWriterStatusMask(uint32_t* c_mask)
{
    *c_mask &= CYCLONE_WRITER_STATUS_MASK;
}

void StatusMaskConverter::FilterDataReaderStatusMask(uint32_t* c_mask)
{
    *c_mask &= CYCLONE_READER_STATUS_MASK;
}