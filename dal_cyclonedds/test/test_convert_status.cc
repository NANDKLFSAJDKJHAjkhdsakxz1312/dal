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
#include "dal/qos_policy.h"
#include "dal_cyclonedds/converter/StatusConverter.hpp"

TEST(ConvertInconsistentTopicStatusFromCycloneddsToDal, StatusConverter)
{
    dds_inconsistent_topic_status_t c_status;
    dal_inconsistent_topic_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromCycloneddsToDal(&c_status,
                                                                                   &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
}

TEST(ConvertSampleLostStatusFromCycloneddsToDal, StatusConverter)
{
    dds_sample_lost_status_t c_status;
    dal_sample_lost_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromCycloneddsToDal(&c_status, &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
}

TEST(ConvertSampleRejectedStatusFromCycloneddsToDal, StatusConverter)
{
    dds_sample_rejected_status_t c_status;
    dal_sample_rejected_status_t h_status;
    c_status.last_reason = DDS_REJECTED_BY_INSTANCES_LIMIT;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromCycloneddsToDal(&c_status, &h_status);
    EXPECT_NE(h_status.last_reason, DAL_REJECTED_BY_SAMPLES_LIMIT);
    EXPECT_EQ(h_status.last_reason, DAL_REJECTED_BY_INSTANCES_LIMIT);
}

TEST(ConvertLivelinessLostStatusFromCycloneddsToDal, StatusConverter)
{
    dds_liveliness_lost_status_t c_status;
    dal_liveliness_lost_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromCycloneddsToDal(&c_status, &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
}

TEST(ConvertLivelinessChangedStatusFromCycloneddsToDal, StatusConverter)
{
    dds_liveliness_changed_status_t c_status;
    dal_liveliness_changed_status_t h_status;
    c_status.alive_count = 100l;
    c_status.not_alive_count = 200l;
    c_status.alive_count_change = 300l;
    c_status.not_alive_count_change = 400l;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromCycloneddsToDal(&c_status,
                                                                                   &h_status);
    EXPECT_EQ(h_status.alive_count, c_status.alive_count);
    EXPECT_EQ(h_status.not_alive_count, c_status.not_alive_count);
    EXPECT_EQ(h_status.alive_count_change, c_status.alive_count_change);
    EXPECT_EQ(h_status.not_alive_count_change, c_status.not_alive_count_change);
}

TEST(ConvertOfferedDeadlineMissedStatusFromCycloneddsToDal, StatusConverter)
{
    dds_offered_deadline_missed_status_t c_status;
    dal_offered_deadline_missed_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromCycloneddsToDal(&c_status, &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
}

TEST(ConvertRequestedDeadlineMissedStatusFromCycloneddsToDal, StatusConverter)
{
    dds_requested_deadline_missed_status_t c_status;
    dal_requested_deadline_missed_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromCycloneddsToDal(&c_status, &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
}

TEST(ConvertOfferedIncompatibleQosStatusFromCycloneddsToDal, StatusConverter)
{
    dds_offered_incompatible_qos_status_t c_status;
    dal_offered_incompatible_qos_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    c_status.last_policy_id = DDS_ENTITYFACTORY_QOS_POLICY_ID;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromCycloneddsToDal(&c_status,
                                                                                        &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
    EXPECT_NE(h_status.last_policy_id, DAL_TIMEBASEDFILTER_QOS_POLICY_ID);
    EXPECT_EQ(h_status.last_policy_id, DAL_ENTITYFACTORY_QOS_POLICY_ID);
}

TEST(ConvertRequestedIncompatibleQosStatusFromCycloneddsToDal, StatusConverter)
{
    dds_requested_incompatible_qos_status_t c_status;
    dal_requested_incompatible_qos_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    c_status.last_policy_id = DDS_ENTITYFACTORY_QOS_POLICY_ID;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromCycloneddsToDal(&c_status,
                                                                                        &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
    EXPECT_NE(h_status.last_policy_id, DAL_TIMEBASEDFILTER_QOS_POLICY_ID);
    EXPECT_EQ(h_status.last_policy_id, DAL_ENTITYFACTORY_QOS_POLICY_ID);
}

TEST(ConvertPublicationMatchedStatusFromCycloneddsToDal, StatusConverter)
{
    dds_publication_matched_status_t c_status;
    dal_publication_matched_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    c_status.current_count = 10l;
    c_status.current_count_change = 20l;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromCycloneddsToDal(&c_status,
                                                                                        &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
    EXPECT_EQ(h_status.current_count, c_status.current_count);
    EXPECT_EQ(h_status.current_count_change, c_status.current_count_change);
}

TEST(ConvertSubscriptionMatchedStatusFromCycloneddsToDal, StatusConverter)
{
    dds_subscription_matched_status_t c_status;
    dal_subscription_matched_status_t h_status;
    c_status.total_count = 100l;
    c_status.total_count_change = 200l;
    c_status.current_count = 10l;
    c_status.current_count_change = 20l;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromCycloneddsToDal(&c_status,
                                                                                        &h_status);
    EXPECT_EQ(h_status.total_count, c_status.total_count);
    EXPECT_EQ(h_status.total_count_change, c_status.total_count_change);
    EXPECT_EQ(h_status.current_count, c_status.current_count);
    EXPECT_EQ(h_status.current_count_change, c_status.current_count_change);
}