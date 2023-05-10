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

#include <cstdlib>
#include <gtest/gtest.h>
#include "hmw/config_loader.h"
#include "hmw/ret_type.h"
#include "cyclonedds/dds/dds.h"
#include "cyclonedds/dds/ddsrt/environ.h"

TEST(config_loader, test_create_domain_from_config)
{
    hmw_ret_t ret = HMW_RETCODE_ERROR;
    ret = hmw_load_config_from_path("./test_config_loader_resource/cyclonedds_config.xml", nullptr);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_STRNE(getenv("CYCLONEDDS_URI"), NULL);

    const char *config = NULL;
    ddsrt_getenv("CYCLONEDDS_URI", &config);
    dds_entity_t domain_from_conf = dds_create_domain(0, config);
    EXPECT_GT(domain_from_conf, 0);

    dds_domainid_t id = -1;
    dds_get_domainid(domain_from_conf, &id);

    EXPECT_EQ(id, 0);
    
    EXPECT_EQ(dds_delete(domain_from_conf), DDS_RETCODE_OK);
}

TEST(config_loader, test_create_participant_with_config)
{
    hmw_ret_t ret = HMW_RETCODE_ERROR;
    ret = hmw_load_config_from_path("./test_config_loader_resource/cyclonedds_config.xml", nullptr);
    EXPECT_EQ(ret, HMW_RETCODE_OK);
    EXPECT_STRNE(getenv("CYCLONEDDS_URI"), NULL);

    dds_entity_t participant = dds_create_participant(0, NULL, NULL);
    EXPECT_GT(participant, 0);
}