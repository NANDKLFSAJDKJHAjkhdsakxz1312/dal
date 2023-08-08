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
#include "dal_fastdds/converter/StatusConverter.hpp"
#include <fastdds/dds/core/status/BaseStatus.hpp>
#include <fastdds/dds/core/status/SubscriptionMatchedStatus.hpp>
#include <fastdds/dds/core/status/PublicationMatchedStatus.hpp>
#include <fastdds/dds/core/status/DeadlineMissedStatus.hpp>
#include <fastdds/dds/core/status/IncompatibleQosStatus.hpp>
#include <fastdds/dds/core/status/LivelinessChangedStatus.hpp>
#include <fastdds/dds/core/status/SampleRejectedStatus.hpp>

TEST(inconsistent_topic_status_convert, test_convert_status)
{
    InconsistentTopicStatus fstatus;
    dal_inconsistent_topic_status_t hstatus;
    fstatus.total_count = 100l;
    fstatus.total_count_change = 200l;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromFastddsToDal(&fstatus,
                                                                                   &hstatus);
    EXPECT_EQ(hstatus.total_count, fstatus.total_count);
}

TEST(sample_rejected_status_convert, test_convert_status)
{
    SampleRejectedStatus fstatus;
    dal_sample_rejected_status_t hstatus;
    fstatus.last_reason = REJECTED_BY_INSTANCES_LIMIT;
    StatusConverter::GetInstance()->ConvertSampleRejectedStatusFromFastddsToDal(&fstatus, &hstatus);
    EXPECT_NE(hstatus.last_reason, DAL_REJECTED_BY_SAMPLES_LIMIT);
    EXPECT_EQ(hstatus.last_reason, DAL_REJECTED_BY_INSTANCES_LIMIT);
}

TEST(liveliness_changed_status_convert, test_convert_status)
{
    LivelinessChangedStatus fstatus;
    dal_liveliness_changed_status_t hstatus;
    fstatus.alive_count = 100l;
    fstatus.not_alive_count = 200l;
    fstatus.alive_count_change = 300l;
    fstatus.not_alive_count_change = 400l;
    StatusConverter::GetInstance()->ConvertLivelinessChangedStatusFromFastddsToDal(&fstatus,
                                                                                   &hstatus);
    EXPECT_EQ(hstatus.alive_count, fstatus.alive_count);
    EXPECT_EQ(hstatus.not_alive_count, fstatus.not_alive_count);
    EXPECT_EQ(hstatus.alive_count_change, fstatus.alive_count_change);
    EXPECT_EQ(hstatus.not_alive_count_change, fstatus.not_alive_count_change);
}

TEST(offered_incompatible_qos_status_convert, test_convert_status)
{
    OfferedIncompatibleQosStatus fstatus;
    dal_offered_incompatible_qos_status_t hstatus;
    fstatus.total_count = 100l;
    fstatus.total_count_change = 200l;
    fstatus.last_policy_id = ENTITYFACTORY_QOS_POLICY_ID;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromFastddsToDal(&fstatus,
                                                                                        &hstatus);
    EXPECT_EQ(hstatus.total_count, fstatus.total_count);
    EXPECT_EQ(hstatus.total_count_change, fstatus.total_count_change);
    EXPECT_NE(hstatus.last_policy_id, DAL_TIMEBASEDFILTER_QOS_POLICY_ID);
    EXPECT_EQ(hstatus.last_policy_id, DAL_ENTITYFACTORY_QOS_POLICY_ID);
}
