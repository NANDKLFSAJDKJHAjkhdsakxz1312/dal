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
#include "dal_cyclonedds/converter/StatusMaskConverter.hpp"

TEST(StatusMaskConverter, test_ConvertStatusMaskFromDalToCyclonedds)
{
    uint32_t mask;
    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToCyclonedds(DAL_SAMPLE_LOST_STATUS,
                                                                             &mask);
    EXPECT_EQ(mask, DDS_SAMPLE_LOST_STATUS);

    uint32_t cyclone_all_mask =
        DDS_INCONSISTENT_TOPIC_STATUS | DDS_OFFERED_DEADLINE_MISSED_STATUS |
        DDS_REQUESTED_DEADLINE_MISSED_STATUS | DDS_OFFERED_INCOMPATIBLE_QOS_STATUS |
        DDS_REQUESTED_INCOMPATIBLE_QOS_STATUS | DDS_SAMPLE_LOST_STATUS |
        DDS_SAMPLE_REJECTED_STATUS | DDS_DATA_ON_READERS_STATUS | DDS_DATA_AVAILABLE_STATUS |
        DDS_LIVELINESS_LOST_STATUS | DDS_LIVELINESS_CHANGED_STATUS |
        DDS_PUBLICATION_MATCHED_STATUS | DDS_SUBSCRIPTION_MATCHED_STATUS;

    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToCyclonedds(DAL_ANY_STATUS, &mask);
    EXPECT_EQ(mask, cyclone_all_mask);

    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToCyclonedds(
        DAL_DATA_AVAILABLE_STATUS, &mask);
    EXPECT_EQ(mask, DDS_DATA_AVAILABLE_STATUS);
}
