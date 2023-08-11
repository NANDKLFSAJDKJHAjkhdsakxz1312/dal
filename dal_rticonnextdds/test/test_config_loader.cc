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
#include "dal/config_loader.h"
#include "dal/ret_type.h"
#include "dal/domain_participant.h"
#include "dal/publisher.h"
#include "dal_rticonnextdds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_rticonnextdds/config_manager/ConfigManager.hpp"

#include "ndds/ndds_c.h"

#include "mj_interfaces/msg/mjtype.hpp"

TEST(rti_qos_default, config_loader)
{
    DDS_DomainParticipantFactory* factory = DDS_DomainParticipantFactory_get_instance();
    DDS_DomainParticipantQos* r_part_qos = new DDS_DomainParticipantQos();
    DDS_DomainParticipantFactory_get_default_participant_qos(factory, r_part_qos);
    DDS_DomainParticipant* r_participant = DDS_DomainParticipantFactory_create_participant(
        factory, 23, r_part_qos, NULL, DDS_STATUS_MASK_NONE);

    DDS_PublisherQos* r_pub_qos = new DDS_PublisherQos();
    DDS_DomainParticipant_get_default_publisher_qos(r_participant, r_pub_qos);
    DDS_Publisher* r_pub = DDS_DomainParticipant_create_publisher(
        r_participant, r_pub_qos, NULL, DDS_STATUS_MASK_NONE);

    DDS_DataWriterQos* r_writer_qos = new DDS_DataWriterQos();
    DDS_Publisher_get_default_datawriter_qos(r_pub, r_writer_qos);

    EXPECT_EQ(r_writer_qos->durability.kind, DDS_VOLATILE_DURABILITY_QOS);
    EXPECT_EQ(r_writer_qos->reliability.kind, DDS_RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(r_writer_qos->history.kind, DDS_KEEP_LAST_HISTORY_QOS);
    EXPECT_EQ(r_writer_qos->liveliness.kind, DDS_AUTOMATIC_LIVELINESS_QOS);
}

TEST(config_loader_code_takes_effect, config_loader)
{
    dal_ret_t ret = DAL_RETCODE_ERROR;
    setenv("NDDS_USER_QOS_SET_FLAG", "0", 1);
    setenv(
        "DAL_CONFIG_PATH", "./DAL_RTI_USER_QOS_PROFILES_wrong.xml", 1);
    ret = dal_load_config_from_path("./DAL_RTI_USER_QOS_PROFILES_wrong.xml", nullptr);
    EXPECT_EQ(ret, DAL_RETCODE_ERROR);

    const char* flag = getenv("NDDS_USER_QOS_SET_FLAG");
    EXPECT_STREQ(flag, "0");

    dal_domain_participant_t* participant =
        dal_create_domain_participant(20, DAL_PARTICIPANT_QOS_DEFAULT, NULL, DAL_ANY_STATUS);

    dal_publisher_t* pub = dal_domain_participant_create_publisher(
        participant, DAL_PUBLISHER_QOS_DEFAULT, NULL, DAL_ANY_STATUS);

    dal_type_support_t* ts =
        dal_create_type_support((void*)(mj_interfaces::msg::Mjtype::FullyQualifiedName()));
    ret = dal_type_support_register_type(ts, participant, dal_type_support_get_type_name(ts));

    dal_topic_t* topic = dal_domain_participant_create_topic(participant,
                                                             "HelloWorldTopic",
                                                             dal_type_support_get_type_name(ts),
                                                             DAL_TOPIC_QOS_DEFAULT,
                                                             NULL,
                                                             DAL_ANY_STATUS);

    dal_datawriter_qos_t* d_writer_qos = dal_create_default_datawriter_qos();
    EXPECT_EQ(d_writer_qos->durability.kind, DAL_TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(d_writer_qos->reliability.kind, DAL_RELIABLE_RELIABILITY_QOS);

    d_writer_qos->durability.kind = DAL_TRANSIENT_DURABILITY_QOS;
    d_writer_qos->reliability.kind = DAL_BEST_EFFORT_RELIABILITY_QOS;
    d_writer_qos->history.kind = DAL_KEEP_ALL_HISTORY_QOS;
    d_writer_qos->liveliness.kind = DAL_MANUAL_BY_TOPIC_LIVELINESS_QOS;

    dal_datawriter_t* writer =
        dal_publisher_create_datawriter(pub, topic, d_writer_qos, NULL, DAL_ANY_STATUS);
    EXPECT_NE(writer->handle_, nullptr);

    auto writer_impl = reinterpret_cast<DalDataWriterImpl*>(writer->handle_);
    auto r_writer = writer_impl->RtiddsDataWriter();
    DDS_DataWriterQos* r_qos = new DDS_DataWriterQos();
    EXPECT_EQ(DDS_DataWriter_get_qos(r_writer, r_qos), DDS_RETCODE_OK);

    EXPECT_EQ(r_qos->durability.kind, DDS_TRANSIENT_DURABILITY_QOS);
    EXPECT_EQ(r_qos->reliability.kind, DDS_BEST_EFFORT_RELIABILITY_QOS);
    EXPECT_EQ(r_qos->history.kind, DDS_KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(r_qos->liveliness.kind, DDS_MANUAL_BY_TOPIC_LIVELINESS_QOS);
}

TEST(rti_qos_by_profile, config_loader)
{
    DDS_DomainParticipantFactoryQos* r_factory_qos = new DDS_DomainParticipantFactoryQos();
    DDS_DomainParticipantFactory* factory = DDS_DomainParticipantFactory_get_instance();
    DDS_ReturnCode_t retcode = DDS_DomainParticipantFactory_get_qos(factory, r_factory_qos);
    EXPECT_EQ(retcode, DDS_RETCODE_OK);

    const char* url_profiles[1] = {"./DAL_RTI_USER_QOS_PROFILES.xml"};
    DDS_StringSeq_from_array(&r_factory_qos->profile.url_profile, url_profiles, 1);
    retcode = DDS_DomainParticipantFactory_set_qos(factory, r_factory_qos);
    EXPECT_EQ(retcode, DDS_RETCODE_OK);

    DDS_DomainParticipantQos* r_part_qos = new DDS_DomainParticipantQos();
    DDS_DomainParticipantFactory_get_default_participant_qos(factory, r_part_qos);
    DDS_DomainParticipant* r_participant = DDS_DomainParticipantFactory_create_participant(
        factory, 23, r_part_qos, NULL, DDS_STATUS_MASK_NONE);

    DDS_PublisherQos* r_pub_qos = new DDS_PublisherQos();
    DDS_DomainParticipant_get_default_publisher_qos(r_participant, r_pub_qos);
    DDS_Publisher* r_pub = DDS_DomainParticipant_create_publisher(
        r_participant, r_pub_qos, NULL, DDS_STATUS_MASK_NONE);

    DDS_DataWriterQos* r_writer_qos = new DDS_DataWriterQos();
    DDS_Publisher_get_default_datawriter_qos(r_pub, r_writer_qos);

    EXPECT_EQ(r_writer_qos->durability.kind, DDS_TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(r_writer_qos->reliability.kind, DDS_RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(r_writer_qos->history.kind, DDS_KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(r_writer_qos->liveliness.kind, DDS_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
}

TEST(config_loader_api_takes_effect, config_loader)
{
    dal_ret_t ret = DAL_RETCODE_ERROR;
    setenv("NDDS_USER_QOS_SET_FLAG", "0", 1);
    setenv("DAL_CONFIG_PATH", "./DAL_RTI_USER_QOS_PROFILES_2.xml", 1);
    ret = dal_load_config_from_path("./DAL_RTI_USER_QOS_PROFILES.xml", nullptr);
    EXPECT_EQ(ret, DAL_RETCODE_OK);

    const char* flag = getenv("NDDS_USER_QOS_SET_FLAG");
    EXPECT_STREQ(flag, "1");

    dal_domain_participant_t* participant =
        dal_create_domain_participant(20, DAL_PARTICIPANT_QOS_DEFAULT, NULL, DAL_ANY_STATUS);

    dal_publisher_t* pub = dal_domain_participant_create_publisher(
        participant, DAL_PUBLISHER_QOS_DEFAULT, NULL, DAL_ANY_STATUS);

    dal_type_support_t* ts =
        dal_create_type_support((void*)(mj_interfaces::msg::Mjtype::FullyQualifiedName()));
    ret = dal_type_support_register_type(ts, participant, dal_type_support_get_type_name(ts));

    dal_topic_t* topic = dal_domain_participant_create_topic(participant,
                                                             "HelloWorldTopic",
                                                             dal_type_support_get_type_name(ts),
                                                             DAL_TOPIC_QOS_DEFAULT,
                                                             NULL,
                                                             DAL_ANY_STATUS);

    dal_datawriter_qos_t* d_writer_qos = dal_create_default_datawriter_qos();
    EXPECT_EQ(d_writer_qos->durability.kind, DAL_TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(d_writer_qos->reliability.kind, DAL_RELIABLE_RELIABILITY_QOS);

    d_writer_qos->durability.kind = DAL_TRANSIENT_DURABILITY_QOS;
    d_writer_qos->reliability.kind = DAL_BEST_EFFORT_RELIABILITY_QOS;

    dal_datawriter_t* writer =
        dal_publisher_create_datawriter(pub, topic, d_writer_qos, NULL, DAL_ANY_STATUS);
    EXPECT_NE(writer->handle_, nullptr);

    auto writer_impl = reinterpret_cast<DalDataWriterImpl*>(writer->handle_);
    auto r_writer = writer_impl->RtiddsDataWriter();
    DDS_DataWriterQos* r_qos = new DDS_DataWriterQos();
    EXPECT_EQ(DDS_DataWriter_get_qos(r_writer, r_qos), DDS_RETCODE_OK);

    EXPECT_EQ(r_qos->durability.kind, DDS_TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(r_qos->reliability.kind, DDS_RELIABLE_RELIABILITY_QOS);
    EXPECT_EQ(r_qos->history.kind, DDS_KEEP_ALL_HISTORY_QOS);
    EXPECT_EQ(r_qos->liveliness.kind, DDS_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS);
}

TEST(config_loader_env_takes_effect, config_loader)
{
    dal_ret_t ret = DAL_RETCODE_ERROR;
    setenv("NDDS_USER_QOS_SET_FLAG", "0", 1);
    setenv("DAL_CONFIG_PATH", "./DAL_RTI_USER_QOS_PROFILES_2.xml", 1);
    ret = dal_load_config_from_path("./DAL_RTI_USER_QOS_PROFILES_wrong.xml", nullptr);
    EXPECT_EQ(ret, DAL_RETCODE_OK);

    const char* flag = getenv("NDDS_USER_QOS_SET_FLAG");
    EXPECT_STREQ(flag, "1");

    dal_domain_participant_t* participant =
        dal_create_domain_participant(20, DAL_PARTICIPANT_QOS_DEFAULT, NULL, DAL_ANY_STATUS);

    dal_publisher_t* pub = dal_domain_participant_create_publisher(
        participant, DAL_PUBLISHER_QOS_DEFAULT, NULL, DAL_ANY_STATUS);

    dal_type_support_t* ts =
        dal_create_type_support((void*)(mj_interfaces::msg::Mjtype::FullyQualifiedName()));
    ret = dal_type_support_register_type(ts, participant, dal_type_support_get_type_name(ts));

    dal_topic_t* topic = dal_domain_participant_create_topic(participant,
                                                             "HelloWorldTopic",
                                                             dal_type_support_get_type_name(ts),
                                                             DAL_TOPIC_QOS_DEFAULT,
                                                             NULL,
                                                             DAL_ANY_STATUS);

    dal_datawriter_qos_t* d_writer_qos = dal_create_default_datawriter_qos();
    EXPECT_EQ(d_writer_qos->durability.kind, DAL_TRANSIENT_LOCAL_DURABILITY_QOS);
    EXPECT_EQ(d_writer_qos->reliability.kind, DAL_RELIABLE_RELIABILITY_QOS);

    d_writer_qos->durability.kind = DAL_TRANSIENT_DURABILITY_QOS;
    d_writer_qos->reliability.kind = DAL_BEST_EFFORT_RELIABILITY_QOS;

    dal_datawriter_t* writer =
        dal_publisher_create_datawriter(pub, topic, d_writer_qos, NULL, DAL_ANY_STATUS);
    EXPECT_NE(writer->handle_, nullptr);

    auto writer_impl = reinterpret_cast<DalDataWriterImpl*>(writer->handle_);
    auto r_writer = writer_impl->RtiddsDataWriter();
    DDS_DataWriterQos* r_qos = new DDS_DataWriterQos();
    EXPECT_EQ(DDS_DataWriter_get_qos(r_writer, r_qos), DDS_RETCODE_OK);

    EXPECT_EQ(r_qos->durability.kind, DDS_VOLATILE_DURABILITY_QOS);
    EXPECT_EQ(r_qos->reliability.kind, DDS_BEST_EFFORT_RELIABILITY_QOS);
    EXPECT_EQ(r_qos->history.kind, DDS_KEEP_LAST_HISTORY_QOS);
    EXPECT_EQ(r_qos->liveliness.kind, DDS_AUTOMATIC_LIVELINESS_QOS);
}


