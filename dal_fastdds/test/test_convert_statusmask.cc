/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <gtest/gtest.h>
#include "dal_fastdds/converter/StatusMaskConverter.hpp"
#include <fastdds/dds/core/status/StatusMask.hpp>

TEST(convert_statusmask, test_convert_statusmask)
{
    StatusMask mask;
    EXPECT_EQ(StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToFastdds(0x00000001 << 8u, &mask), DAL_RETCODE_OK);
    EXPECT_TRUE(mask.is_active(StatusMask(0x00000001 << 8u)));
    EXPECT_FALSE(mask.is_active(StatusMask(0x00000001 << 7u)));
}
