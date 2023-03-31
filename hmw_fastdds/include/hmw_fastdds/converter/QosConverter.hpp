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

#ifndef _HMW_FASTDDS_QOS_CONVERTER_HPP_
#define _HMW_FASTDDS_QOS_CONVERTER_HPP_

#include "hmw/ret_type.h"
#include "hmw/locator.h"
#include "hmw/domain_participant.h"
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>

using namespace eprosima::fastdds::dds;

class QosConverter
{
private:
    hmw_ret_t SetUnicastLocatorsToFastddsParticipantQos(SEQUENCE_BASE* seq,
                                                        DomainParticipantQos* fqos);

    hmw_ret_t SetMulticastLocatorsToFastddsParticipantQos(SEQUENCE_BASE* seq,
                                                          DomainParticipantQos* fqos);

    void AddUnicastLocatorsToWhiteList(SEQUENCE_BASE* seq, DomainParticipantQos* fqos);

    void LoadFlowControlProfilesFromPathToParticipantQos(DomainParticipantQos* fqos);

    bool is_flow_controller_profiles_exist;

    std::string flow_controller_name;

protected:
    QosConverter();
    static QosConverter* singleton_;

public:
    QosConverter(QosConverter& other) = delete;
    void operator=(const QosConverter&) = delete;
    static QosConverter* GetInstance();

    hmw_ret_t ConvertParticipantQosFromHmwToFastdds(hmw_domain_participant_qos_t* hqos,
                                                    DomainParticipantQos* fqos);

    hmw_ret_t ConvertPublisherQosFromHmwToFastdds(hmw_publisher_qos_t* hqos, PublisherQos* fqos);

    hmw_ret_t ConvertSubscriberQosFromHmwToFastdds(hmw_subscriber_qos_t* hqos, SubscriberQos* fqos);

    hmw_ret_t ConvertTopicQosFromHmwToFastdds(hmw_topic_qos_t* hqos, TopicQos* fqos);

    hmw_ret_t ConvertDataWriterQosFromHmwToFastdds(hmw_datawriter_qos_t* hqos, DataWriterQos* fqos);

    hmw_ret_t ConvertDataReaderQosFromHmwToFastdds(hmw_datareader_qos_t* hqos, DataReaderQos* fqos);
};

#endif  // _HMW_FASTDDS_QOS_CONVERTER_HPP_