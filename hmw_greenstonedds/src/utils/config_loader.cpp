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

#include "hmw_greenstonedds/utils/ReferenceCount.hpp"
#include "hmw/config_loader.h"

hmw_ret_t hmw_load_config_from_path(const char* path, void* config)
{
    if (!config) {
        return HMW_RETCODE_ERROR;
    }
    GsddsConfig* gsdds_conf = (GsddsConfig*)config;
    ConfigParse* configParser = ConfigParse::GetInstance();
    configParser->LoadCfgFile(path);
    hmw_ret_t ret = HMW_RETCODE_ERROR;

    if (strlen(gsdds_conf->participant_qos_conf_name) != 0) {
        gsdds_conf->participant_qos =
            configParser->GetParticipantQosFromJson(gsdds_conf->participant_qos_conf_name);
        if (gsdds_conf->participant_qos == nullptr) {
            return HMW_RETCODE_ERROR;
        }
        ret = HMW_RETCODE_OK;
    }

    if (strlen(gsdds_conf->publisher_qos_conf_name) != 0) {
        gsdds_conf->publisher_qos =
            configParser->GetPubQosFromJson(gsdds_conf->publisher_qos_conf_name);
        if (gsdds_conf->publisher_qos == nullptr) {
            return HMW_RETCODE_ERROR;
        }
        ret = HMW_RETCODE_OK;
    }

    if (strlen(gsdds_conf->subscriber_qos_conf_name) != 0) {
        gsdds_conf->subscriber_qos =
            configParser->GetSubQosFromJson(gsdds_conf->subscriber_qos_conf_name);
        if (gsdds_conf->subscriber_qos == nullptr) {
            return HMW_RETCODE_ERROR;
        }
        ret = HMW_RETCODE_OK;
    }

    if (strlen(gsdds_conf->writer_qos_conf_name) != 0) {
        gsdds_conf->writer_qos =
            configParser->GetWriterQosFromJson(gsdds_conf->writer_qos_conf_name);
        if (gsdds_conf->writer_qos == nullptr) {
            return HMW_RETCODE_ERROR;
        }
        ret = HMW_RETCODE_OK;
    }

    if (strlen(gsdds_conf->reader_qos_conf_name) != 0) {
        gsdds_conf->reader_qos =
            configParser->GetReaderQosFromJson(gsdds_conf->reader_qos_conf_name);
        if (gsdds_conf->reader_qos == nullptr) {
            return HMW_RETCODE_ERROR;
        }
        ret = HMW_RETCODE_OK;
    }

    if (strlen(gsdds_conf->topic_qos_name) != 0) {
        gsdds_conf->topic_qos = configParser->GetTopicQosFromJson(gsdds_conf->topic_qos_name);
        if (gsdds_conf->topic_qos == nullptr) {
            return HMW_RETCODE_ERROR;
        }
        ret = HMW_RETCODE_OK;
    }

    return ret;
}
