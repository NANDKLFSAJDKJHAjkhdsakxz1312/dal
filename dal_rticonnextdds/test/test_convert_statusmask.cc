/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <gtest/gtest.h>
#include "dal_rticonnextdds/converter/StatusMaskConverter.hpp"

TEST(test_ConvertStatusMaskFromDalToRtidds, StatusMaskConverter)
{
    DDS_StatusMask mask;
    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToRtidds(DAL_SAMPLE_LOST_STATUS, &mask);
    EXPECT_EQ(mask, DDS_SAMPLE_LOST_STATUS);

    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToRtidds(DAL_DATA_AVAILABLE_STATUS, &mask);
    EXPECT_EQ(mask, DDS_DATA_AVAILABLE_STATUS);
}
