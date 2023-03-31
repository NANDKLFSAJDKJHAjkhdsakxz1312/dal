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
#include "hmw_greenstonedds/converter/StatusConverter.hpp"

TEST(inconsistent_topic_status_convert, test_convert_status)
{
    dds::core::status::InconsistentTopicStatus fstatus;
    hmw_inconsistent_topic_status_t hstatus;
    fstatus.total_count(100l);
    fstatus.total_count_change(2001);
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromGsddsToHmw(&fstatus,
                                                                                 &hstatus);
    EXPECT_EQ(hstatus.total_count, fstatus.total_count());
}

TEST(sample_rejected_status_convert, test_convert_status)
{
    dds::core::status::SampleRejectedStatus fstatus;
    hmw_sample_rejected_status_t hstatus;
    fstatus.last_reason(DDS::SampleRejectedStatusKind::REJECTED_BY_INSTANCES_LIMIT);
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromGsddsToHmw(&fstatus, &hstatus);
    EXPECT_NE(hstatus.last_reason, HMW_REJECTED_BY_SAMPLES_LIMIT);
    EXPECT_EQ(hstatus.last_reason, HMW_REJECTED_BY_INSTANCES_LIMIT);
}

TEST(liveliness_changed_status_convert, test_convert_status)
{
    dds::core::status::LivelinessChangedStatus fstatus;
    hmw_liveliness_changed_status_t hstatus;
    fstatus.alive_count(100l);
    fstatus.not_alive_count(200l);
    fstatus.alive_count_change(300l);
    fstatus.not_alive_count_change(400l);
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromGsddsToHmw(&fstatus,
                                                                                 &hstatus);
    EXPECT_EQ(hstatus.alive_count, fstatus.alive_count());
    EXPECT_EQ(hstatus.not_alive_count, fstatus.not_alive_count());
    EXPECT_EQ(hstatus.alive_count_change, fstatus.alive_count_change());
    EXPECT_EQ(hstatus.not_alive_count_change, fstatus.not_alive_count_change());
}

TEST(offered_incompatible_qos_status_convert, test_convert_status)
{
    dds::core::status::OfferedIncompatibleQosStatus fstatus;
    hmw_offered_incompatible_qos_status_t hstatus;
    fstatus.total_count(100l);
    fstatus.total_count_change(200l);
    fstatus.last_policy_id(ENTITYFACTORY_QOS_POLICY_ID);
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromGsddsToHmw(&fstatus,
                                                                                      &hstatus);
    EXPECT_EQ(hstatus.total_count, fstatus.total_count());
    EXPECT_EQ(hstatus.total_count_change, fstatus.total_count_change());
    EXPECT_NE(hstatus.last_policy_id, HMW_TIMEBASEDFILTER_QOS_POLICY_ID);
    EXPECT_EQ(hstatus.last_policy_id, HMW_ENTITYFACTORY_QOS_POLICY_ID);
}
