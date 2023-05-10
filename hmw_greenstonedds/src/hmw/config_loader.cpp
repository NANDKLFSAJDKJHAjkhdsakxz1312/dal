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
#include <unistd.h>
#include "hmw/config_loader.h"
#include "hmw_greenstonedds/utils/log.hpp"
#include "hmw_greenstonedds/hmw/GsddsConfigLoaderInfo.hpp"

GsddsConfigLoaderInfo gs_conf = {.participant_qos_conf_name = "participant_cfg",
                                 .publisher_qos_conf_name = "publisher_cfg",
                                 .subscriber_qos_conf_name = "subscriber_cfg",
                                 .writer_qos_conf_name = "writer_cfg",
                                 .reader_qos_conf_name = "reader_cfg",
                                 .topic_qos_conf_name = "topic_cfg"};

hmw_ret_t hmw_load_config_from_path(const char* path, void* config)
{
    (void*)config;

    if (access(path, F_OK) != 0) {
        LOG_ERROR_WITH_LOCATION() << "config file " << path << " not exist." << LOG_ENDL;
        return HMW_RETCODE_OK;
    }

    ConfigParse* configParser = ConfigParse::GetInstance();
    configParser->LoadCfgFile(path);

    gs_conf.participant_qos =
        configParser->GetParticipantQosFromJson(gs_conf.participant_qos_conf_name);
    if (gs_conf.participant_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "participant qos config not defined in Json." << LOG_ENDL;
    }

    gs_conf.publisher_qos = configParser->GetPubQosFromJson(gs_conf.publisher_qos_conf_name);
    if (gs_conf.publisher_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "pub qos config not defined in Json." << LOG_ENDL;
    }

    gs_conf.subscriber_qos = configParser->GetSubQosFromJson(gs_conf.subscriber_qos_conf_name);
    if (gs_conf.subscriber_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "sub qos config not defined in Json." << LOG_ENDL;
    }

    gs_conf.writer_qos = configParser->GetWriterQosFromJson(gs_conf.writer_qos_conf_name);
    if (gs_conf.writer_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "writer qos config not defined in Json." << LOG_ENDL;
    }

    gs_conf.reader_qos = configParser->GetReaderQosFromJson(gs_conf.reader_qos_conf_name);
    if (gs_conf.reader_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "reader qos config not defined in Json." << LOG_ENDL;
    }

    gs_conf.topic_qos = configParser->GetTopicQosFromJson(gs_conf.topic_qos_conf_name);
    if (gs_conf.topic_qos == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "topic qos config not defined in Json." << LOG_ENDL;
    }


    return HMW_RETCODE_OK;
}
