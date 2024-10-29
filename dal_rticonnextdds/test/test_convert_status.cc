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

int main(int argc, char **argv) {
    const char* dalImpl = std::getenv("DAL_IMPLEMENTATION");
    if (dalImpl && std::strcmp(dalImpl, "rticonnextdds") != 0) {
        std::cout << "DAL_IMPLEMENTATION should be set to rticonnextdds." << std::endl;
        return -1;
    }

    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
