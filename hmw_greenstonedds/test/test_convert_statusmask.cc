/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#include <gtest/gtest.h>

#include "hmw_greenstonedds/converter/StatusMaskConverter.hpp"
#include <dcps/dds_base_type.h>

TEST(convert_statusmask, test_convert_statusmask)
{
    DDS::StatusMask mask;
    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToGsdds(
        0x00000001 << 8u, &mask);
    EXPECT_TRUE(mask == (0x00000001 << 8u));
    EXPECT_FALSE(mask == (0x00000001 << 7u));
}
