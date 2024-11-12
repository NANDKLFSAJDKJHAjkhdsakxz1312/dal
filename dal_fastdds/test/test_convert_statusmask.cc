/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <cstring>
#include <gtest/gtest.h>
#include "dal_fastdds/converter/StatusMaskConverter.hpp"
#include <fastdds/dds/core/status/StatusMask.hpp>
#include "ScopedEnvVar.hpp"

TEST(convert_statusmask, test_convert_statusmask)
{
    StatusMask mask;
    EXPECT_EQ(StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToFastdds(0x00000001 << 8u, &mask), DAL_RETCODE_OK);
    EXPECT_TRUE(mask.is_active(StatusMask(0x00000001 << 8u)));
    EXPECT_FALSE(mask.is_active(StatusMask(0x00000001 << 7u)));
}

int main(int argc, char **argv) {
    const char* dalImpl = std::getenv("DAL_IMPLEMENTATION");
    if (dalImpl && std::strcmp(dalImpl, "fastdds") != 0) {
        std::cerr << "Error: DAL_IMPLEMENTATION must be empty or set to 'fastdds'." << std::endl;
        return -1;
    }
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}