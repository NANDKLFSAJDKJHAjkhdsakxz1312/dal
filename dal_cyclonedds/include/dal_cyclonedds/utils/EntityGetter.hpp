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

#ifndef _DAL_CYCLONEDDS_ENTITY_GETTER_HPP_
#define _DAL_CYCLONEDDS_ENTITY_GETTER_HPP_

#include "dal/domain_participant.h"
#include "dal/publisher.h"
#include "dal/subscriber.h"
#include "dal/topic.h"
#include "dal_cyclonedds/entity_impl/DalTopicImpl.hpp"
#include "dal_cyclonedds/entity_impl/DalDomainParticipantImpl.hpp"
#include "dal_cyclonedds/entity_impl/DalPublisherImpl.hpp"
#include "dal_cyclonedds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_cyclonedds/entity_impl/DalSubscriberImpl.hpp"
#include "dal_cyclonedds/entity_impl/DalDataReaderImpl.hpp"

inline dds_entity_t get_cyclone_domain_participant(dal_domain_participant_t* participant)
{
    if (!participant || !participant->handle_) {
        return -1;
    }
    return reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_)
        ->CycloneddsDomainParticipant();
}

inline dds_entity_t get_cyclone_publisher(dal_publisher_t* publisher)
{
    if (!publisher || !publisher->handle_) {
        return -1;
    }
    return reinterpret_cast<DalPublisherImpl*>(publisher->handle_)->CycloneddsPublisher();
}

inline dds_entity_t get_cyclone_subscriber(dal_subscriber_t* subscriber)
{
    if (!subscriber || !subscriber->handle_) {
        return -1;
    }
    return reinterpret_cast<DalSubscriberImpl*>(subscriber->handle_)->CycloneddsSubscriber();
}

inline dds_entity_t get_cyclone_topic(dal_topic_t* topic)
{
    if (!topic || !topic->handle_) {
        return -1;
    }
    return reinterpret_cast<DalTopicImpl*>(topic->handle_)->CycloneddsTopic();
}

inline dds_entity_t get_cyclone_topic_desc(dal_topic_description_t* topic_desc)
{
    if (!topic_desc || !topic_desc->handle_) {
        return -1;
    }
    return reinterpret_cast<DalTopicImpl*>(topic_desc->handle_)->CycloneddsTopic();
}

inline dds_entity_t get_cyclone_datawriter(dal_datawriter_t* datawriter)
{
    if (!datawriter || !datawriter->handle_) {
        return -1;
    }
    return reinterpret_cast<DalDataWriterImpl*>(datawriter->handle_)->CycloneddsDataWriter();
}

inline dds_entity_t get_cyclone_datareader(dal_datareader_t* datareader)
{
    if (!datareader || !datareader->handle_) {
        return -1;
    }
    return reinterpret_cast<DalDataReaderImpl*>(datareader->handle_)->CycloneddsDataReader();
}

#endif  // _DAL_CYCLONEDDS_ENTITY_GETTER_HPP_