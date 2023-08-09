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
#include "dal_rticonnextdds/converter/StatusConverter.hpp"

TEST(ConvertInconsistentTopicStatusFromRtiddsToDal, StatusConverter)
{
    DDS_InconsistentTopicStatus r_status;
    dal_inconsistent_topic_status_t d_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromRtiddsToDal(&r_status,
                                                                                   &d_status);
    EXPECT_EQ(d_status.total_count, r_status.total_count);
    EXPECT_EQ(d_status.total_count_change, r_status.total_count_change);
}

TEST(ConvertSampleLostStatusFromRtiddsToDal, StatusConverter)
{
    DDS_SampleLostStatus r_status;
    dal_sample_lost_status_t d_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertSampleLostStatusFromRtiddsToDal(&r_status, &d_status);
    EXPECT_EQ(d_status.total_count, r_status.total_count);
    EXPECT_EQ(d_status.total_count_change, r_status.total_count_change);
}

TEST(ConvertSampleRejectedStatusFromRtiddsToDal, StatusConverter)
{
    DDS_SampleRejectedStatus r_status;
    dal_sample_rejected_status_t d_status;
    r_status.last_reason = DDS_REJECTED_BY_INSTANCES_LIMIT;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromRtiddsToDal(&r_status, &d_status);
    EXPECT_NE(d_status.last_reason, DAL_REJECTED_BY_SAMPLES_LIMIT);
    EXPECT_EQ(d_status.last_reason, DAL_REJECTED_BY_INSTANCES_LIMIT);
}

TEST(ConvertLivelinessLostStatusFromRtiddsToDal, StatusConverter)
{
    DDS_LivelinessLostStatus r_status;
    dal_liveliness_lost_status_t d_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromRtiddsToDal(&r_status, &d_status);
    EXPECT_EQ(d_status.total_count, r_status.total_count);
    EXPECT_EQ(d_status.total_count_change, r_status.total_count_change);
}

TEST(ConvertLivelinessChangedStatusFromRtiddsToDal, StatusConverter)
{
    DDS_LivelinessChangedStatus r_status;
    dal_liveliness_changed_status_t d_status;
    r_status.alive_count = 100l;
    r_status.not_alive_count = 200l;
    r_status.alive_count_change = 300l;
    r_status.not_alive_count_change = 400l;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromRtiddsToDal(&r_status,
                                                                                   &d_status);
    EXPECT_EQ(d_status.alive_count, r_status.alive_count);
    EXPECT_EQ(d_status.not_alive_count, r_status.not_alive_count);
    EXPECT_EQ(d_status.alive_count_change, r_status.alive_count_change);
    EXPECT_EQ(d_status.not_alive_count_change, r_status.not_alive_count_change);
}

TEST(ConvertOfferedDeadlineMissedStatusFromRtiddsToDal, StatusConverter)
{
    DDS_OfferedDeadlineMissedStatus r_status;
    dal_offered_deadline_missed_status_t d_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromRtiddsToDal(&r_status, &d_status);
    EXPECT_EQ(d_status.total_count, r_status.total_count);
    EXPECT_EQ(d_status.total_count_change, r_status.total_count_change);
}

TEST(ConvertRequestedDeadlineMissedStatusFromRtiddsToDal, StatusConverter)
{
    DDS_RequestedDeadlineMissedStatus r_status;
    dal_requested_deadline_missed_status_t d_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertRequestedDeadlineMissedStatusFromRtiddsToDal(&r_status, &d_status);
    EXPECT_EQ(d_status.total_count, r_status.total_count);
    EXPECT_EQ(d_status.total_count_change, r_status.total_count_change);
}

TEST(ConvertOfferedIncompatibleQosStatusFromRtiddsToDal, StatusConverter)
{
    DDS_OfferedIncompatibleQosStatus r_status;
    dal_offered_incompatible_qos_status_t d_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    r_status.last_policy_id = DDS_ENTITYFACTORY_QOS_POLICY_ID;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromRtiddsToDal(&r_status,
                                                                                        &d_status);
    EXPECT_EQ(d_status.total_count, r_status.total_count);
    EXPECT_EQ(d_status.total_count_change, r_status.total_count_change);
    EXPECT_NE(d_status.last_policy_id, DAL_TIMEBASEDFILTER_QOS_POLICY_ID);
    EXPECT_EQ(d_status.last_policy_id, DAL_ENTITYFACTORY_QOS_POLICY_ID);
}

TEST(ConvertRequestedIncompatibleQosStatusFromRtiddsToDal, StatusConverter)
{
    DDS_RequestedIncompatibleQosStatus r_status;
    dal_requested_incompatible_qos_status_t d_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    r_status.last_policy_id = DDS_ENTITYFACTORY_QOS_POLICY_ID;
    StatusConverter::GetInstance()->ConvertRequestedIncompatibleQosStatusFromRtiddsToDal(&r_status,
                                                                                        &d_status);
    EXPECT_EQ(d_status.total_count, r_status.total_count);
    EXPECT_EQ(d_status.total_count_change, r_status.total_count_change);
    EXPECT_NE(d_status.last_policy_id, DAL_TIMEBASEDFILTER_QOS_POLICY_ID);
    EXPECT_EQ(d_status.last_policy_id, DAL_ENTITYFACTORY_QOS_POLICY_ID);
}

TEST(ConvertPublicationMatchedStatusFromRtiddsToDal, StatusConverter)
{
    DDS_PublicationMatchedStatus r_status;
    dal_publication_matched_status_t d_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    r_status.current_count = 10l;
    r_status.current_count_change = 20l;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromRtiddsToDal(&r_status,
                                                                                        &d_status); 
    EXPECT_EQ(d_status.total_count, r_status.total_count);
    EXPECT_EQ(d_status.total_count_change, r_status.total_count_change);
    EXPECT_EQ(d_status.current_count, r_status.current_count);
    EXPECT_EQ(d_status.current_count_change, r_status.current_count_change);
}

TEST(ConvertSubscriptionMatchedStatusFromRtiddsToDal, StatusConverter)
{
    DDS_SubscriptionMatchedStatus r_status;
    dal_subscription_matched_status_t d_status;
    r_status.total_count = 100l;
    r_status.total_count_change = 200l;
    r_status.current_count = 10l;
    r_status.current_count_change = 20l;
    StatusConverter::GetInstance()->ConvertSubscriptionMatchedStatusFromRtiddsToDal(&r_status,
                                                                                        &d_status); 
    EXPECT_EQ(d_status.total_count, r_status.total_count);
    EXPECT_EQ(d_status.total_count_change, r_status.total_count_change);
    EXPECT_EQ(d_status.current_count, r_status.current_count);
    EXPECT_EQ(d_status.current_count_change, r_status.current_count_change);
}