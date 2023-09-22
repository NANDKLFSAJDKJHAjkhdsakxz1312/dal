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