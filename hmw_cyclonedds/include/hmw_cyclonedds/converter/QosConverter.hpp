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

#ifndef _HMW_CYCLONEDDS_QOS_CONVERTER_HPP_
#define _HMW_CYCLONEDDS_QOS_CONVERTER_HPP_

#include <string>
#include "dds/dds.h"
#include "dds/ddsi/ddsi_xqos.h"
#include "dds/ddsi/ddsi_plist.h"
#include "dds/ddsi/ddsi_ipaddr.h"
#include "hmw/ret_type.h"
#include "hmw/locator.h"
#include "hmw/domain_participant.h"

class QosConverter
{
private:
    hmw_ret_t SetUnicastLocatorsToCycloneddsParticipantQos(SEQUENCE_BASE* seq,
                                                        nn_locators_t* c_cast);

    hmw_ret_t SetMulticastLocatorsToCycloneddsParticipantQos(SEQUENCE_BASE* seq,
                                                          nn_locators_t* c_cast);

    void AddUnicastLocatorsToWhiteList(SEQUENCE_BASE* seq, dds_qos_t* c_qos);

    void LoadFlowControlProfilesFromPathToParticipantQos(dds_qos_t* c_qos);

    bool is_flow_controller_profiles_exist;

    std::string flow_controller_name;

protected:
    QosConverter();
    static QosConverter* singleton_;

public:
    QosConverter(QosConverter& other) = delete;
    void operator=(const QosConverter&) = delete;
    static QosConverter* GetInstance();

    hmw_ret_t ConvertParticipantQosFromHmwToCyclonedds(hmw_domain_participant_qos_t* h_qos,
                                                    dds_qos_t* c_qos);

    hmw_ret_t ConvertPublisherQosFromHmwToCyclonedds(hmw_publisher_qos_t* h_qos, dds_qos_t* c_qos);

    hmw_ret_t ConvertSubscriberQosFromHmwToCyclonedds(hmw_subscriber_qos_t* h_qos, dds_qos_t* c_qos);

    hmw_ret_t ConvertTopicQosFromHmwToCyclonedds(hmw_topic_qos_t* h_qos, dds_qos_t* c_qos);

    hmw_ret_t ConvertDataWriterQosFromHmwToCyclonedds(hmw_datawriter_qos_t* h_qos, dds_qos_t* c_qos);

    hmw_ret_t ConvertDataReaderQosFromHmwToCyclonedds(hmw_datareader_qos_t* h_qos, dds_qos_t* c_qos);
};

#endif  // _HMW_CYCLONEDDS_QOS_CONVERTER_HPP_