/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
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
    if ((participant == nullptr) || (participant->handle_ == nullptr)) {
        return nullptr;
    }

    return reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_)
        ->FastddsDomainParticipant();
}

inline Publisher* get_fastdds_publisher(dal_publisher_t* publisher)
{
    if ((publisher == nullptr) || (publisher->handle_ == nullptr)) {
        return nullptr;
    }

    return reinterpret_cast<DalPublisherImpl*>(publisher->handle_)->FastddsPublisher();
}

inline DataWriter* get_fastdds_datawriter(dal_datawriter_t* datawriter)
{
    if ((datawriter == nullptr) || (datawriter->handle_ == nullptr)) {
        return nullptr;
    }

    return reinterpret_cast<DalDataWriterImpl*>(datawriter->handle_)->FastddsDataWriter();
}

inline Topic* get_fastdds_topic(dal_topic_t* topic)
{
    if ((topic == nullptr) || (topic->handle_ == nullptr)) {
        return nullptr;
    }

    return reinterpret_cast<DalTopicImpl*>(topic->handle_)->FastddsTopic();
}


inline Topic* get_fastdds_topic_desc(dal_topic_description_t* topic_desc)
{
    if ((topic_desc == nullptr) || (topic_desc->handle_ == nullptr)) {
        return nullptr;
    }

    return reinterpret_cast<DalTopicImpl*>(topic_desc->handle_)->FastddsTopic();
}

inline Subscriber* get_fastdds_subscriber(dal_subscriber_t* subscriber)
{
    if ((subscriber == nullptr) || (subscriber->handle_ == nullptr)) {
        return nullptr;
    }

    return reinterpret_cast<DalSubscriberImpl*>(subscriber->handle_)->FastddsSubscriber();
}

inline DataReader* get_fastdds_datareader(dal_datareader_t* datareader)
{
    if ((datareader == nullptr) || (datareader->handle_ == nullptr)) {
        return nullptr;
    }

    return reinterpret_cast<DalDataReaderImpl*>(datareader->handle_)->FastddsDataReader();
}

#endif  // _DAL_FASTDDS_ENTITY_GETTER_HPP_