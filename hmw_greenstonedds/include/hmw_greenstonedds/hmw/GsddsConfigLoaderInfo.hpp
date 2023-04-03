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

#ifndef _HMW_GREENSTONEDDS_VALUE_FROM_JSON_CONFIG_HPP_
#define _HMW_GREENSTONEDDS_VALUE_FROM_JSON_CONFIG_HPP_

#include "dcps/dds.h"
#include "hmw_greenstonedds/utils/ConfigParse.h"

/* This struct is used to get qos configuration of specific entity
from GreenstoneDDS Json file.

Usage:
  hmw_ret_t hmw_load_config_from_path(path, [config])

In this struct, user can specify entity's config name in Json,
and call hmw_load_config_from_path, then you will get specific
qos struct. */

struct GsddsConfigLoaderInfo
{
    const char* participant_qos_conf_name;
    const char* publisher_qos_conf_name;
    const char* subscriber_qos_conf_name;
    const char* writer_qos_conf_name;
    const char* reader_qos_conf_name;
    const char* topic_qos_conf_name;
    ParticipantQosPtr participant_qos = nullptr;
    PublisherQosPtr publisher_qos = nullptr;
    SubscriberQosPtr subscriber_qos = nullptr;
    WriterQosPtr writer_qos = nullptr;
    ReaderQosPtr reader_qos = nullptr;
    TopicQosPtr topic_qos = nullptr;
};

#endif  // _HMW_GREENSTONEDDS_VALUE_FROM_JSON_CONFIG_HPP_