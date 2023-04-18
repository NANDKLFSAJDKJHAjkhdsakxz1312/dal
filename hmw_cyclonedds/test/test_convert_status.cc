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

#include <gtest/gtest.h>
#include "hmw/qos_policy.h"
#include "hmw_cyclonedds/converter/StatusConverter.hpp"

TEST(StatusConverter, ConvertInconsistentTopicStatusFromCycloneddsToHmw)
{
    dds_inconsistent_topic_status_t c_status;
    hmw_inconsistent_topic_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromCycloneddsToHmw(&c_status,
                                                                                   &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
}

TEST(StatusConverter, ConvertSampleLostStatusFromCycloneddsToHmw)
{
    dds_sample_lost_status_t c_status;
    hmw_sample_lost_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromCycloneddsToHmw(&c_status, &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
}

TEST(StatusConverter, ConvertSampleRejectedStatusFromCycloneddsToHmw)
{
    dds_sample_rejected_status_t c_status;
    hmw_sample_rejected_status_t h_status;
    c_status.last_reason = DDS_REJECTED_BY_INSTANCES_LIMIT;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromCycloneddsToHmw(&c_status, &h_status);
    EXPECT_NE(h_status.last_reason, HMW_REJECTED_BY_SAMPLES_LIMIT);
    EXPECT_EQ(h_status.last_reason, HMW_REJECTED_BY_INSTANCES_LIMIT);
}

TEST(StatusConverter, ConvertLivelinessLostStatusFromCycloneddsToHmw)
{
    dds_liveliness_lost_status_t c_status;
    hmw_liveliness_lost_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromCycloneddsToHmw(&c_status, &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
}

TEST(StatusConverter, ConvertLivelinessChangedStatusFromCycloneddsToHmw)
{
    dds_liveliness_changed_status_t c_status;
    hmw_liveliness_changed_status_t h_status;
    c_status.alive_count = 100l;
    c_status.not_alive_count = 200l;
    c_status.alive_count_change = 300l;
    c_status.not_alive_count_change = 400l;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromCycloneddsToHmw(&c_status,
                                                                                   &h_status);
    EXPECT_EQ(h_status.alive_count, c_status.alive_count);
    EXPECT_EQ(h_status.not_alive_count, c_status.not_alive_count);
    EXPECT_EQ(h_status.alive_count_change, c_status.alive_count_change);
    EXPECT_EQ(h_status.not_alive_count_change, c_status.not_alive_count_change);
}

TEST(StatusConverter, ConvertOfferedDeadlineMissedStatusFromCycloneddsToHmw)
{
    dds_offered_deadline_missed_status_t c_status;
    hmw_offered_deadline_missed_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromCycloneddsToHmw(&c_status, &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
}

TEST(StatusConverter, ConvertRequestedDeadlineMissedStatusFromCycloneddsToHmw)
{
    dds_requested_deadline_missed_status_t c_status;
    hmw_requested_deadline_missed_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromCycloneddsToHmw(&c_status, &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
}

TEST(StatusConverter, ConvertOfferedIncompatibleQosStatusFromCycloneddsToHmw)
{
    dds_offered_incompatible_qos_status_t c_status;
    hmw_offered_incompatible_qos_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    c_status.last_policy_id = DDS_ENTITYFACTORY_QOS_POLICY_ID;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromCycloneddsToHmw(&c_status,
                                                                                        &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
    EXPECT_NE(h_status.last_policy_id, HMW_TIMEBASEDFILTER_QOS_POLICY_ID);
    EXPECT_EQ(h_status.last_policy_id, HMW_ENTITYFACTORY_QOS_POLICY_ID);
}

TEST(StatusConverter, ConvertRequestedIncompatibleQosStatusFromCycloneddsToHmw)
{
    dds_requested_incompatible_qos_status_t c_status;
    hmw_requested_incompatible_qos_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    c_status.last_policy_id = DDS_ENTITYFACTORY_QOS_POLICY_ID;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromCycloneddsToHmw(&c_status,
                                                                                        &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
    EXPECT_NE(h_status.last_policy_id, HMW_TIMEBASEDFILTER_QOS_POLICY_ID);
    EXPECT_EQ(h_status.last_policy_id, HMW_ENTITYFACTORY_QOS_POLICY_ID);
}

TEST(StatusConverter, ConvertPublicationMatchedStatusFromCycloneddsToHmw)
{
    dds_publication_matched_status_t c_status;
    hmw_publication_matched_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    c_status.current_count = 10l;
    c_status.current_count_change = 20l;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromCycloneddsToHmw(&c_status,
                                                                                        &h_status); 
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
    EXPECT_EQ(h_status.current_count, c_status.current_count);
    EXPECT_EQ(h_status.current_count_change, c_status.current_count_change);
}

TEST(StatusConverter, ConvertSubscriptionMatchedStatusFromCycloneddsToHmw)
{
    dds_subscription_matched_status_t c_status;
    hmw_subscription_matched_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    c_status.current_count = 10l;
    c_status.current_count_change = 20l;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromCycloneddsToHmw(&c_status,
                                                                                        &h_status); 
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
    EXPECT_EQ(h_status.current_count, c_status.current_count);
    EXPECT_EQ(h_status.current_count_change, c_status.current_count_change);
}