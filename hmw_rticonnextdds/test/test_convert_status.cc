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
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"

TEST(ConvertInconsistentTopicStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_InconsistentTopicStatus r_status;
    hmw_inconsistent_topic_status_t h_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromRtiddsToHmw(&r_status,
                                                                                   &h_status);
    EXPECT_EQ(h_status.total_count, r_status.total_count);
    EXPECT_EQ(h_status.total_count_change, r_status.total_count_change);
}

TEST(ConvertSampleLostStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_SampleLostStatus r_status;
    hmw_sample_lost_status_t h_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromRtiddsToHmw(&r_status, &h_status);
    EXPECT_EQ(h_status.total_count, r_status.total_count);
    EXPECT_EQ(h_status.total_count_change, r_status.total_count_change);
}

TEST(ConvertSampleRejectedStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_SampleRejectedStatus r_status;
    hmw_sample_rejected_status_t h_status;
    r_status.last_reason = DDS_REJECTED_BY_INSTANCES_LIMIT;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromRtiddsToHmw(&r_status, &h_status);
    EXPECT_NE(h_status.last_reason, HMW_REJECTED_BY_SAMPLES_LIMIT);
    EXPECT_EQ(h_status.last_reason, HMW_REJECTED_BY_INSTANCES_LIMIT);
}

TEST(ConvertLivelinessLostStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_LivelinessLostStatus r_status;
    hmw_liveliness_lost_status_t h_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromRtiddsToHmw(&r_status, &h_status);
    EXPECT_EQ(h_status.total_count, r_status.total_count);
    EXPECT_EQ(h_status.total_count_change, r_status.total_count_change);
}

TEST(ConvertLivelinessChangedStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_LivelinessChangedStatus r_status;
    hmw_liveliness_changed_status_t h_status;
    r_status.alive_count = 100l;
    r_status.not_alive_count = 200l;
    r_status.alive_count_change = 300l;
    r_status.not_alive_count_change = 400l;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromRtiddsToHmw(&r_status,
                                                                                   &h_status);
    EXPECT_EQ(h_status.alive_count, r_status.alive_count);
    EXPECT_EQ(h_status.not_alive_count, r_status.not_alive_count);
    EXPECT_EQ(h_status.alive_count_change, r_status.alive_count_change);
    EXPECT_EQ(h_status.not_alive_count_change, r_status.not_alive_count_change);
}

TEST(ConvertOfferedDeadlineMissedStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_OfferedDeadlineMissedStatus r_status;
    hmw_offered_deadline_missed_status_t h_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromRtiddsToHmw(&r_status, &h_status);
    EXPECT_EQ(h_status.total_count, r_status.total_count);
    EXPECT_EQ(h_status.total_count_change, r_status.total_count_change);
}

TEST(ConvertRequestedDeadlineMissedStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_RequestedDeadlineMissedStatus r_status;
    hmw_requested_deadline_missed_status_t h_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromRtiddsToHmw(&r_status, &h_status);
    EXPECT_EQ(h_status.total_count, r_status.total_count);
    EXPECT_EQ(h_status.total_count_change, r_status.total_count_change);
}

TEST(ConvertOfferedIncompatibleQosStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_OfferedIncompatibleQosStatus r_status;
    hmw_offered_incompatible_qos_status_t h_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    r_status.last_policy_id = DDS_ENTITYFACTORY_QOS_POLICY_ID;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromRtiddsToHmw(&r_status,
                                                                                        &h_status);
    EXPECT_EQ(h_status.total_count, r_status.total_count);
    EXPECT_EQ(h_status.total_count_change, r_status.total_count_change);
    EXPECT_NE(h_status.last_policy_id, HMW_TIMEBASEDFILTER_QOS_POLICY_ID);
    EXPECT_EQ(h_status.last_policy_id, HMW_ENTITYFACTORY_QOS_POLICY_ID);
}

TEST(ConvertRequestedIncompatibleQosStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_RequestedIncompatibleQosStatus r_status;
    hmw_requested_incompatible_qos_status_t h_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    r_status.last_policy_id = DDS_ENTITYFACTORY_QOS_POLICY_ID;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromRtiddsToHmw(&r_status,
                                                                                        &h_status);
    EXPECT_EQ(h_status.total_count, r_status.total_count);
    EXPECT_EQ(h_status.total_count_change, r_status.total_count_change);
    EXPECT_NE(h_status.last_policy_id, HMW_TIMEBASEDFILTER_QOS_POLICY_ID);
    EXPECT_EQ(h_status.last_policy_id, HMW_ENTITYFACTORY_QOS_POLICY_ID);
}

TEST(ConvertPublicationMatchedStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_PublicationMatchedStatus r_status;
    hmw_publication_matched_status_t h_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    r_status.current_count = 10l;
    r_status.current_count_change = 20l;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromRtiddsToHmw(&r_status,
                                                                                        &h_status); 
    EXPECT_EQ(h_status.total_count, r_status.total_count);
    EXPECT_EQ(h_status.total_count_change, r_status.total_count_change);
    EXPECT_EQ(h_status.current_count, r_status.current_count);
    EXPECT_EQ(h_status.current_count_change, r_status.current_count_change);
}

TEST(ConvertSubscriptionMatchedStatusFromRtiddsToHmw, StatusConverter)
{
    DDS_SubscriptionMatchedStatus r_status;
    hmw_subscription_matched_status_t h_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    r_status.current_count = 10l;
    r_status.current_count_change = 20l;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromRtiddsToHmw(&r_status,
                                                                                        &h_status); 
    EXPECT_EQ(h_status.total_count, r_status.total_count);
    EXPECT_EQ(h_status.total_count_change, r_status.total_count_change);
    EXPECT_EQ(h_status.current_count, r_status.current_count);
    EXPECT_EQ(h_status.current_count_change, r_status.current_count_change);
}