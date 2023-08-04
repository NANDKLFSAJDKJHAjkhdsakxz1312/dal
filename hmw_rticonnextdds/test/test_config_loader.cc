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
#include "hmw/domain_participant.h"
#include "hmw/publisher.h"
#include "hmw_rticonnextdds/entity_impl/HmwDataWriterImpl.hpp"
#include "hmw_rticonnextdds/config_manager/ConfigManager.hpp"

#include "ndds/ndds_c.h"

#include "mj_interfaces/msg/mjtype.hpp"

TEST(config_loader_api_takes_effect, config_loader)
{
	hmw_ret_t ret = HMW_RETCODE_ERROR;
    // setenv("DAL_CONFIG_PATH", "./USER_QOS_PROFILES_2.xml", 1);
    // ret = hmw_load_config_from_path("./USER_QOS_PROFILES.xml", nullptr);
    // EXPECT_EQ(ret, HMW_RETCODE_OK);
    // EXPECT_STREQ(getenv("NDDS_QOS_PROFILES"), "./USER_QOS_PROFILES.xml");


	setenv("NDDS_QOS_PROFILES", "./HMW_RTI_USER_QOS_PROFILES.xml", 1);

    hmw_domain_participant_t* participant =
        hmw_create_domain_participant(20, HMW_PARTICIPANT_QOS_DEFAULT, NULL, HMW_ANY_STATUS);

    hmw_publisher_t* pub = hmw_domain_participant_create_publisher(
        participant, HMW_PUBLISHER_QOS_DEFAULT, NULL, HMW_ANY_STATUS);

    hmw_type_support_t* ts =
        hmw_create_type_support((void*)(mj_interfaces::msg::Mjtype::FullyQualifiedName()));
    ret = hmw_type_support_register_type(ts, participant, hmw_type_support_get_type_name(ts));

    hmw_topic_t* topic = hmw_domain_participant_create_topic(participant,
                                                             "HelloWorldTopic",
                                                             hmw_type_support_get_type_name(ts),
                                                             HMW_TOPIC_QOS_DEFAULT,
                                                             NULL,
                                                             HMW_ANY_STATUS);

    hmw_datawriter_qos_t* h_writer_qos = create_default_datawriter_qos();
    EXPECT_EQ(h_writer_qos->durability.kind, HMW_TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(h_writer_qos->reliability.kind, HMW_RELIABLE_RELIABILITY_QOS);

	h_writer_qos->durability.kind = HMW_TRANSIENT_DURABILITY_QOS;
	h_writer_qos->reliability.kind = HMW_BEST_EFFORT_RELIABILITY_QOS;

    hmw_datawriter_t* writer = hmw_publisher_create_datawriter(
        pub, topic, HMW_DATAWRITER_QOS_DEFAULT, NULL, HMW_ANY_STATUS);
    EXPECT_NE(writer->handle_, nullptr);

    auto writer_impl = reinterpret_cast<HmwDataWriterImpl*>(writer->handle_);
    auto r_writer = writer_impl->RtiddsDataWriter();
	DDS_DataWriterQos* r_qos = new DDS_DataWriterQos();
	EXPECT_EQ(DDS_DataWriter_get_qos(r_writer, r_qos), DDS_RETCODE_OK);

	EXPECT_EQ(r_qos->durability.kind, DDS_TRANSIENT_LOCAL_DURABILITY_QOS);
	EXPECT_EQ(r_qos->reliability.kind, DDS_RELIABLE_RELIABILITY_QOS);
}
