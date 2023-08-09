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

#ifndef _DAL_FASTDDS_QOS_CONVERTER_HPP_
#define _DAL_FASTDDS_QOS_CONVERTER_HPP_

#include "dal/ret_type.h"
#include "dal/locator.h"
#include "dal/domain_participant.h"
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>

using namespace eprosima::fastdds::dds;

class QosConverter
{
private:
    dal_ret_t SetUnicastLocatorsToFastddsParticipantQos(SEQUENCE_BASE* seq,
                                                        DomainParticipantQos* f_qos);

    dal_ret_t SetMulticastLocatorsToFastddsParticipantQos(SEQUENCE_BASE* seq,
                                                          DomainParticipantQos* f_qos);

    void AddUnicastLocatorsToWhiteList(SEQUENCE_BASE* seq, DomainParticipantQos* f_qos);

    void LoadFlowControlProfilesFromPathToParticipantQos(DomainParticipantQos* f_qos);

    bool is_flow_controller_profiles_exist;

    std::string flow_controller_name;

protected:
    QosConverter();
    static QosConverter* singleton_;

public:
    QosConverter(QosConverter& other) = delete;
    void operator=(const QosConverter&) = delete;
    static QosConverter* GetInstance();

    dal_ret_t ConvertParticipantQosFromDalToFastdds(dal_domain_participant_qos_t* d_qos,
                                                    DomainParticipantQos* f_qos);

    dal_ret_t ConvertPublisherQosFromDalToFastdds(dal_publisher_qos_t* d_qos, PublisherQos* f_qos);

    dal_ret_t ConvertSubscriberQosFromDalToFastdds(dal_subscriber_qos_t* d_qos, SubscriberQos* f_qos);

    dal_ret_t ConvertTopicQosFromDalToFastdds(dal_topic_qos_t* d_qos, TopicQos* f_qos);

    dal_ret_t ConvertDataWriterQosFromDalToFastdds(dal_datawriter_qos_t* d_qos, DataWriterQos* f_qos);

    dal_ret_t ConvertDataReaderQosFromDalToFastdds(dal_datareader_qos_t* d_qos, DataReaderQos* f_qos);
};

#endif  // _DAL_FASTDDS_QOS_CONVERTER_HPP_