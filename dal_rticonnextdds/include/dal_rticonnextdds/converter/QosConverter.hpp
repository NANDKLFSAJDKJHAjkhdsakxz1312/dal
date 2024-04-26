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

#ifndef _DAL_RTICONNEXTDDS_QOS_CONVERTER_HPP_
#define _DAL_RTICONNEXTDDS_QOS_CONVERTER_HPP_

#include <string>
#include "ndds/ndds_c.h"
#include "ndds/ndds_namespace_cpp.h"
#include "ndds/dds_c/dds_c_infrastructure.h"
#include "ndds/dds_c/dds_c_domain.h"
#include "ndds/dds_c/dds_c_publication.h"
#include "ndds/dds_c/dds_c_subscription.h"
#include "ndds/dds_c/dds_c_topic.h"
#include "dal/string_sequence.h"
#include "dal/ret_type.h"
#include "dal/locator.h"
#include "dal/domain_participant.h"

class QosConverter
{
private:
    void AddUnicastLocatorsToWhiteList(SEQUENCE_BASE* seq, DDS_DomainParticipantQos* r_qos);

protected:
    QosConverter();
    static QosConverter* singleton_;

public:
    QosConverter(QosConverter& other) = delete;
    void operator=(const QosConverter&) = delete;
    static QosConverter* GetInstance();

    dal_ret_t SetUnicastToRtiddsParticipantQos(dal_domain_participant_qos_t* d_qos,
                                               DDS_DomainParticipantQos* r_qos);

    dal_ret_t SetMulticastToRtiddsParticipantQos(dal_domain_participant_qos_t* d_qos,
                                                 DDS_DomainParticipantQos* r_qos);

    dal_ret_t ConvertParticipantQosFromDalToRtidds(dal_domain_participant_qos_t* d_qos,
                                                   DDS_DomainParticipantQos* r_qos);

    dal_ret_t ConvertPublisherQosFromDalToRtidds(dal_publisher_qos_t* d_qos,
                                                 DDS_PublisherQos* r_qos);

    dal_ret_t ConvertSubscriberQosFromDalToRtidds(dal_subscriber_qos_t* d_qos,
                                                  DDS_SubscriberQos* r_qos);

    dal_ret_t ConvertTopicQosFromDalToRtidds(dal_topic_qos_t* d_qos, DDS_TopicQos* r_qos);

    dal_ret_t ConvertDataWriterQosFromDalToRtidds(dal_datawriter_qos_t* d_qos,
                                                  DDS_DataWriterQos* r_qos);

    dal_ret_t ConvertDataReaderQosFromDalToRtidds(dal_datareader_qos_t* d_qos,
                                                  DDS_DataReaderQos* r_qos);

    void CreateFlowController(DDS_DomainParticipant* r_qos);
    void OptimizeParticipantQosInCyberRT(DDS_DomainParticipantQos* r_qos);
};

#endif  // _DAL_RTICONNEXTDDS_QOS_CONVERTER_HPP_