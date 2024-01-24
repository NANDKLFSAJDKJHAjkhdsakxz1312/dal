/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <gtest/gtest.h>
#include "dal_cyclonedds/utils/DomainConfigMap.hpp"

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
