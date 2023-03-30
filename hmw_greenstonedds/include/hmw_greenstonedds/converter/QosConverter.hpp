/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#ifndef _HMW_GSDDS_QOS_CONVERTER_HPP_
#define _HMW_GSDDS_QOS_CONVERTER_HPP_

#include "hmw/ret_type.h"
#include "hmw/sequence_base.h"
#include "hmw/locator.h"
#include "hmw/domain_participant.h"
#include "hmw_greenstonedds/utils/ConfigParse.h"
#include "hmw_greenstonedds/converter/LocatorKindConverter.hpp"
#include "hmw_greenstonedds/utils/StringUtils.hpp"
#include "hmw_greenstonedds/utils/log.hpp"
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


// #ifdef __cplusplus
// extern "C" {
// #endif

/*
class MockEntityQos
{
public:
    dds::pub::PublisherQos GsPuberQos;
    dds::sub::SubscriberQos GsSuberQos;
    dds::pub::DataWriterQos GsDwQos;
    dds::sub::DataReaderQos GsDrQos;
    dds::topic::TopicQos GsTopicQos;
public:
    MockEntityQos(MockEntityQos& other) = delete;
    void operator=(const MockEntityQos&) = delete;
    static MockEntityQos* GetInstance();

    DDS::ReturnCode_t get_default_publisher_qos(dds::pub::PublisherQos* qosPolicy);
    DDS::ReturnCode_t get_default_subscriber_qos(dds::sub::SubscriberQos* qosPolicy);
    DDS::ReturnCode_t get_default_datawriter_qos(dds::pub::DataWriterQos* qosPolicy);
    DDS::ReturnCode_t get_default_datareader_qos(dds::sub::DataReaderQos* qosPolicy);
    DDS::ReturnCode_t get_default_tpoic_qos(dds::topic::TopicQos* qosPolicy);
protected:
    MockEntityQos();
    static MockEntityQos* singleton_;
};
*/

typedef std::shared_ptr<dds::domain::DomainParticipantQos> GsParticipantQosPtr;
typedef std::shared_ptr<dds::pub::PublisherQos> GsPublisherQosPtr;
typedef std::shared_ptr<dds::sub::SubscriberQos> GsSubscriberQosPtr;
typedef std::shared_ptr<dds::pub::DataWriterQos> GsWriterQosPtr;
typedef std::shared_ptr<dds::sub::DataReaderQos> GsReaderQosPtr;
typedef std::shared_ptr<dds::topic::TopicQos> GsTopicQosPtr;

class QosConverter
{
private:
hmw_ret_t SetUnicastLocatorsToGsddsParticipantQos(SEQUENCE_BASE* seq,
                                                  GsParticipantQosPtr &g_qos);

hmw_ret_t SetMulticastLocatorsToGsddsParticipantQos(SEQUENCE_BASE* seq,
                                                    GsParticipantQosPtr &g_qos);
protected:
    QosConverter();
    static QosConverter* singleton_;

public:
    QosConverter(QosConverter& other) = delete;
    void operator=(const QosConverter&) = delete;
    static QosConverter* GetInstance();

    hmw_ret_t
    ConvertParticipantQosFromHmwToGsdds(hmw_domain_participant_qos_t* hqos,
                                        GsParticipantQosPtr &g_qos);

    hmw_ret_t ConvertPublisherQosFromHmwToGsdds(hmw_publisher_qos_t* hqos,
                                                GsPublisherQosPtr &g_qos);

    hmw_ret_t ConvertSubscriberQosFromHmwToGsdds(hmw_subscriber_qos_t* hqos,
                                                 GsSubscriberQosPtr &g_qos);

    hmw_ret_t ConvertTopicQosFromHmwToGsdds(hmw_topic_qos_t* hqos,
                                            GsTopicQosPtr &g_qos);

    hmw_ret_t ConvertDataWriterQosFromHmwToGsdds(hmw_datawriter_qos_t* hqos,
                                                 GsWriterQosPtr &g_qos);

    hmw_ret_t ConvertDataReaderQosFromHmwToGsdds(hmw_datareader_qos_t* hqos,
                                                 GsReaderQosPtr &g_qos);
};

// #ifdef __cplusplus
// }
// #endif

#endif  // _HMW_GSDDS_QOS_CONVERTER_HPP_
