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

#ifndef _HMW_RTICONNEXTDDS_QOS_CONVERTER_HPP_
#define _HMW_RTICONNEXTDDS_QOS_CONVERTER_HPP_

#include <string>
#include "ndds/ndds_c.h"
#include "ndds/ndds_namespace_cpp.h"
#include "ndds/dds_c/dds_c_infrastructure.h"
#include "ndds/dds_c/dds_c_domain.h"
#include "ndds/dds_c/dds_c_publication.h"
#include "ndds/dds_c/dds_c_subscription.h"
#include "ndds/dds_c/dds_c_topic.h"
#include "hmw/string_sequence.h"
#include "hmw/ret_type.h"
#include "hmw/locator.h"
#include "hmw/domain_participant.h"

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

    hmw_ret_t SetUnicastToRtiddsParticipantQos(hmw_domain_participant_qos_t* h_qos,
                                               DDS_DomainParticipantQos* r_qos);

    hmw_ret_t SetMulticastToRtiddsParticipantQos(hmw_domain_participant_qos_t* h_qos,
                                                 DDS_DomainParticipantQos* r_qos);

    hmw_ret_t ConvertParticipantQosFromHmwToRtidds(hmw_domain_participant_qos_t* h_qos,
                                                   DDS_DomainParticipantQos* r_qos);

    hmw_ret_t ConvertPublisherQosFromHmwToRtidds(hmw_publisher_qos_t* h_qos,
                                                 DDS_PublisherQos* r_qos);

    hmw_ret_t ConvertSubscriberQosFromHmwToRtidds(hmw_subscriber_qos_t* h_qos,
                                                  DDS_SubscriberQos* r_qos);

    hmw_ret_t ConvertTopicQosFromHmwToRtidds(hmw_topic_qos_t* h_qos, DDS_TopicQos* r_qos);

    hmw_ret_t ConvertDataWriterQosFromHmwToRtidds(hmw_datawriter_qos_t* h_qos,
                                                  DDS_DataWriterQos* r_qos);

    hmw_ret_t ConvertDataReaderQosFromHmwToRtidds(hmw_datareader_qos_t* h_qos,
                                                  DDS_DataReaderQos* r_qos);
};

#endif  // _HMW_RTICONNEXTDDS_QOS_CONVERTER_HPP_