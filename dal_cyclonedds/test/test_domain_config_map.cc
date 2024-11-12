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
#include "dal_cyclonedds/utils/DomainConfigMap.hpp"
#include "ScopedEnvVar.hpp"

TEST(map_test, test_domain_config_map)
{
    auto map = DomainConfigMap::GetInstance();
    map->AddDomainConfig(25, 10000);
    EXPECT_EQ(map->GetDomainConfig(25), 10000);

    map->AddDomainConfig(26, 10001);
    EXPECT_EQ(map->GetDomainConfig(26), 10001);

    map->AddDomainConfig(25, 10002);
    EXPECT_EQ(map->GetDomainConfig(25), 10000);

    map->DeleteDomainConfig(25);
    EXPECT_EQ(map->GetDomainConfig(25), -1);
}

int main(int argc, char **argv) {
    const char* dalImpl = std::getenv("DAL_IMPLEMENTATION");
    if (dalImpl && std::strcmp(dalImpl, "cyclonedds") != 0) {
        std::cout << "DAL_IMPLEMENTATION should be set to cyclonedds." << std::endl;
        return -1;
    }

    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}