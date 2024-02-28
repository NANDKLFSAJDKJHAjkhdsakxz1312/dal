/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <gtest/gtest.h>
#include "dal_utils/StrHelper.hpp"

TEST(strdup_test, test_dal_utils)
{
    std::string src = "123456789";
    char* des = dal_strdup(src.c_str());
    EXPECT_STREQ(src.c_str(), des);
    dal_strfree(des);
}
