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

#ifndef _DAL_FASTDDS_ENTITY_GETTER_HPP_
#define _DAL_FASTDDS_ENTITY_GETTER_HPP_

#include "dal/domain_participant.h"
#include "dal/publisher.h"
#include "dal/subscriber.h"
#include "dal/topic.h"
#include "dal_fastdds/entity_impl/DalDomainParticipantImpl.hpp"
#include "dal_fastdds/entity_impl/DalPublisherImpl.hpp"
#include "dal_fastdds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_fastdds/entity_impl/DalTopicImpl.hpp"
#include "dal_fastdds/entity_impl/DalSubscriberImpl.hpp"
#include "dal_fastdds/entity_impl/DalDataReaderImpl.hpp"

using namespace eprosima::fastdds::dds;

inline DomainParticipant* get_fastdds_domain_participant(dal_domain_participant_t* participant)
{
    if (!participant || !participant->handle_) {
        return nullptr;
    }

    return reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_)
        ->FastddsDomainParticipant();
}

inline Publisher* get_fastdds_publisher(dal_publisher_t* publisher)
{
    if (!publisher || !publisher->handle_) {
        return nullptr;
    }

    return reinterpret_cast<DalPublisherImpl*>(publisher->handle_)->FastddsPublisher();
}

inline DataWriter* get_fastdds_datawriter(dal_datawriter_t* datawriter)
{
    if (!datawriter || !datawriter->handle_) {
        return nullptr;
    }

    return reinterpret_cast<DalDataWriterImpl*>(datawriter->handle_)->FastddsDataWriter();
}

inline Topic* get_fastdds_topic(dal_topic_t* topic)
{
    if (!topic || !topic->handle_) {
        return nullptr;
    }

    return reinterpret_cast<DalTopicImpl*>(topic->handle_)->FastddsTopic();
}


inline Topic* get_fastdds_topic_desc(dal_topic_description_t* topic_desc)
{
    if (!topic_desc || !topic_desc->handle_) {
        return nullptr;
    }

    return reinterpret_cast<DalTopicImpl*>(topic_desc->handle_)->FastddsTopic();
}

inline Subscriber* get_fastdds_subscriber(dal_subscriber_t* subscriber)
{
    if (!subscriber || !subscriber->handle_) {
        return nullptr;
    }

    return reinterpret_cast<DalSubscriberImpl*>(subscriber->handle_)->FastddsSubscriber();
}

inline DataReader* get_fastdds_datareader(dal_datareader_t* datareader)
{
    if (!datareader || !datareader->handle_) {
        return nullptr;
    }

    return reinterpret_cast<DalDataReaderImpl*>(datareader->handle_)->FastddsDataReader();
}

#endif  // _DAL_FASTDDS_ENTITY_GETTER_HPP_