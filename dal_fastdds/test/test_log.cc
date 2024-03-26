/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <gtest/gtest.h>
#include "dal_fastdds/utils/log.hpp"

TEST(print_error_log, test_log)
{
    LOG_ERROR() << "test error log" << LOG_ENDL;
    LOG_ERROR_WITH_LOCATION() << "test error log with location" << LOG_ENDL;
}
