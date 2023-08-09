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

#ifndef _DAL_CYCLONEDDS_QOS_CONVERTER_HPP_
#define _DAL_CYCLONEDDS_QOS_CONVERTER_HPP_

#include <string>
#include "dds/dds.h"
#include "dds/ddsi/ddsi_xqos.h"
#include "dds/ddsi/ddsi_plist.h"
#include "dds/ddsi/ddsi_ipaddr.h"
#include "dal/ret_type.h"
#include "dal/locator.h"
#include "dal/domain_participant.h"

class QosConverter
{
private:
    void AddUnicastLocatorsToWhiteList(SEQUENCE_BASE* seq, dds_qos_t* c_qos);

protected:
    QosConverter();
    static QosConverter* singleton_;

public:
    QosConverter(QosConverter& other) = delete;
    void operator=(const QosConverter&) = delete;
    static QosConverter* GetInstance();

    dal_ret_t SetUnicastToCycloneddsParticipantQos(dal_domain_participant_qos_t *d_qos, std::string &config_str);

    dal_ret_t SetMulticastToCycloneddsParticipantQos(dal_domain_participant_qos_t *d_qos, std::string &config_str);

    dal_ret_t ConvertParticipantQosFromDalToCyclonedds(dal_domain_participant_qos_t* d_qos,
                                                    dds_qos_t* c_qos);

    dal_ret_t ConvertPublisherQosFromDalToCyclonedds(dal_publisher_qos_t* d_qos, dds_qos_t* c_qos);

    dal_ret_t ConvertSubscriberQosFromDalToCyclonedds(dal_subscriber_qos_t* d_qos, dds_qos_t* c_qos);

    dal_ret_t ConvertTopicQosFromDalToCyclonedds(dal_topic_qos_t* d_qos, dds_qos_t* c_qos);

    dal_ret_t ConvertDataWriterQosFromDalToCyclonedds(dal_datawriter_qos_t* d_qos, dds_qos_t* c_qos);

    dal_ret_t ConvertDataReaderQosFromDalToCyclonedds(dal_datareader_qos_t* d_qos, dds_qos_t* c_qos);
};

#endif  // _DAL_CYCLONEDDS_QOS_CONVERTER_HPP_