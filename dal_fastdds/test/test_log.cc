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
#include "dal_fastdds/utils/log.hpp"

TEST(print_error_log, test_log)
{
    LOG_ERROR() << "test error log" << LOG_ENDL;
    LOG_ERROR_WITH_LOCATION() << "test error log with location" << LOG_ENDL;
}
