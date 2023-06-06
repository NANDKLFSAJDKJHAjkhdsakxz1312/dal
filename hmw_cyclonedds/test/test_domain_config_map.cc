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
#include "hmw_cyclonedds/utils/DomainConfigMap.hpp"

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
