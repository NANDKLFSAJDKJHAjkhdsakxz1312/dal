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

#include "hmw_fastdds/converter/StatusMaskConverter.hpp"
#include <fastdds/dds/core/status/StatusMask.hpp>

TEST(convert_statusmask, test_convert_statusmask)
{
    StatusMask mask;
    StatusMaskConverter::GetInstance()->ConvertStatusMaskFromHmwToFastdds(
        0x00000001 << 8u, &mask);
    EXPECT_TRUE(mask.is_active(StatusMask(0x00000001 << 8u)));
    EXPECT_FALSE(mask.is_active(StatusMask(0x00000001 << 7u)));
}
