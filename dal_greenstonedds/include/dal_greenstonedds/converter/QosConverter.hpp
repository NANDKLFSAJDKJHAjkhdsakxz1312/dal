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

#ifndef _DAL_GSDDS_QOS_CONVERTER_HPP_
#define _DAL_GSDDS_QOS_CONVERTER_HPP_

#include "dal/ret_type.h"
#include "dal/sequence_base.h"
#include "dal/locator.h"
#include "dal/domain_participant.h"
#include "dal_greenstonedds/utils/ConfigParse.h"
#include "dal_greenstonedds/converter/LocatorKindConverter.hpp"
#include "dal_greenstonedds/utils/StringUtils.hpp"
#include "dal_greenstonedds/utils/log.hpp"
#include <greenstoneDDS/dcps/domain/DomainParticipantFactory.h>
#include <greenstoneDDS/dcps/domain/DomainParticipant.h>
#include <greenstoneDDS/dcps/pub/Publisher.h>
#include <greenstoneDDS/dcps/sub/Subscriber.h>
#include <greenstoneDDS/dcps/domain/DomainParticipantQos.h>
#include <greenstoneDDS/dcps/pub/PublisherQos.h>
#include <greenstoneDDS/dcps/sub/SubscriberQos.h>
#include <greenstoneDDS/dcps/topic/TopicQos.h>
#include <greenstoneDDS/dcps/pub/DataWriterQos.h>
#include <greenstoneDDS/dcps/sub/DataReaderQos.h>
#include <greenstoneDDS/dcps/dds_base_type.h>
#include <greenstoneDDS/dcps/qos/QosPolicy.h>
#include <greenstoneDDS/rtps/ParticipantAttributes.h>
#include <greenstoneDDS/rtps/Locator.h>

typedef std::shared_ptr<dds::domain::DomainParticipantQos> GsParticipantQosPtr;
typedef std::shared_ptr<dds::pub::PublisherQos> GsPublisherQosPtr;
typedef std::shared_ptr<dds::sub::SubscriberQos> GsSubscriberQosPtr;
typedef std::shared_ptr<dds::pub::DataWriterQos> GsWriterQosPtr;
typedef std::shared_ptr<dds::sub::DataReaderQos> GsReaderQosPtr;
typedef std::shared_ptr<dds::topic::TopicQos> GsTopicQosPtr;

class QosConverter
{
private:
    dal_ret_t SetUnicastLocatorsToGsddsParticipantQos(dal_domain_participant_qos_t* h_qos,
                                                      GsParticipantQosPtr& g_qos);

    dal_ret_t SetMulticastLocatorsToGsddsParticipantQos(dal_domain_participant_qos_t* h_qos,
                                                        GsParticipantQosPtr& g_qos);

protected:
    QosConverter();
    static QosConverter* singleton_;

public:
    QosConverter(QosConverter& other) = delete;
    void operator=(const QosConverter&) = delete;
    static QosConverter* GetInstance();

    dal_ret_t ConvertParticipantQosFromDalToGsdds(dal_domain_participant_qos_t* h_qos,
                                                  GsParticipantQosPtr& g_qos);

    dal_ret_t ConvertPublisherQosFromDalToGsdds(dal_publisher_qos_t* h_qos,
                                                GsPublisherQosPtr& g_qos);

    dal_ret_t ConvertSubscriberQosFromDalToGsdds(dal_subscriber_qos_t* h_qos,
                                                 GsSubscriberQosPtr& g_qos);

    dal_ret_t ConvertTopicQosFromDalToGsdds(dal_topic_qos_t* h_qos, GsTopicQosPtr& g_qos);

    dal_ret_t ConvertDataWriterQosFromDalToGsdds(dal_datawriter_qos_t* h_qos, GsWriterQosPtr& g_qos);

    dal_ret_t ConvertDataReaderQosFromDalToGsdds(dal_datareader_qos_t* h_qos, GsReaderQosPtr& g_qos);
};

#endif  // _DAL_GSDDS_QOS_CONVERTER_HPP_
