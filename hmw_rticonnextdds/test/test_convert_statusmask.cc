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
#include "hmw_rticonnextdds/converter/StatusMaskConverter.hpp"

TEST(StatusMaskConverter, test_ConvertStatusMaskFromHmwToRtidds)
{
    DDS_StatusMask mask;
    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToRtidds(HMW_SAMPLE_LOST_STATUS, &mask);
    EXPECT_EQ(mask, DDS_SAMPLE_LOST_STATUS);

    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToRtidds(HMW_ANY_STATUS, &mask);
    EXPECT_EQ(mask, DDS_STATUS_MASK_ALL);

    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToRtidds(HMW_DATA_AVAILABLE_STATUS, &mask);
    EXPECT_EQ(mask, DDS_DATA_AVAILABLE_STATUS);
}
