/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <gtest/gtest.h>
#include "dal/identifier.h"

TEST(print_identifier, test_identifier)
{
    EXPECT_STREQ(dal_get_identifier(), DAL_RTICONNEXTDDS_IDENTIFIER);
}
