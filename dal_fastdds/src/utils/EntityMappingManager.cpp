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

#include "dal_fastdds/utils/EntityMappingManager.hpp"
#include <mutex>
#include <shared_mutex>


void EntityMappingAddDataReader(DataReader* key, dal_datareader_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(datareaderMtx);
    datareaderMap[key] = value;
}

void EntityMappingRemoveDataReader(DataReader* key)
{
    std::unique_lock<std::shared_timed_mutex> lock(datareaderMtx);
    datareaderMap.erase(key);
}

void EntityMappingUpdateDataReader(DataReader* key, dal_datareader_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(datareaderMtx);
    datareaderMap[key] = value;
}

dal_datareader_t* EntityMappingGetDataReader(DataReader* key)
{
    std::shared_lock<std::shared_timed_mutex> lock(datareaderMtx);
    auto it = datareaderMap.find(key);
    if (it != datareaderMap.end()) {
        return it->second;
    }
    return nullptr;
}

dal_datareader_t* EntityMappingGetOrAddDataReader(DataReader* f_reader, dal_datareader_t* d_reader)
{
    std::unique_lock<std::shared_timed_mutex> lock(datareaderMtx);
    auto it = datareaderMap.find(f_reader);
    if (it != datareaderMap.end()) {
        return it->second;
    }
    datareaderMap[f_reader] = d_reader;
    return d_reader;
}

void EntityMappingAddDataWriter(DataWriter* key, dal_datawriter_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(datawriterMtx);
    datawriterMap[key] = value;
}

void EntityMappingRemoveDataWriter(DataWriter* key)
{
    std::unique_lock<std::shared_timed_mutex> lock(datawriterMtx);
    datawriterMap.erase(key);
}

void EntityMappingUpdateDataWriter(DataWriter* key, dal_datawriter_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(datawriterMtx);
    datawriterMap[key] = value;
}

dal_datawriter_t* EntityMappingGetDataWriter(DataWriter* key)
{
    std::shared_lock<std::shared_timed_mutex> lock(datawriterMtx);
    auto it = datawriterMap.find(key);
    if (it != datawriterMap.end()) {
        return it->second;
    }
    return nullptr;
}

dal_datawriter_t* EntityMappingGetOrAddDataWriter(DataWriter* f_writer, dal_datawriter_t* d_writer)
{
    std::unique_lock<std::shared_timed_mutex> lock(datawriterMtx);
    auto it = datawriterMap.find(f_writer);
    if (it != datawriterMap.end()) {
        return it->second;
    }
    datawriterMap[f_writer] = d_writer;
    return d_writer;
}

void EntityMappingAddPublisher(Publisher* key, dal_publisher_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(publisherMtx);
    publisherMap[key] = value;
}

void EntityMappingRemovePublisher(Publisher* key)
{
    std::unique_lock<std::shared_timed_mutex> lock(publisherMtx);
    publisherMap.erase(key);
}

void EntityMappingUpdatePublisher(Publisher* key, dal_publisher_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(publisherMtx);
    publisherMap[key] = value;
}

dal_publisher_t* EntityMappingGetPublisher(Publisher* key)
{
    std::shared_lock<std::shared_timed_mutex> lock(publisherMtx);
    auto it = publisherMap.find(key);
    if (it != publisherMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingAddSubscriber(Subscriber* key, dal_subscriber_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(subscriberMtx);
    subscriberMap[key] = value;
}

void EntityMappingRemoveSubscriber(Subscriber* key)
{
    std::unique_lock<std::shared_timed_mutex> lock(subscriberMtx);
    subscriberMap.erase(key);
}

void EntityMappingUpdateSubscriber(Subscriber* key, dal_subscriber_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(subscriberMtx);
    subscriberMap[key] = value;
}

dal_subscriber_t* EntityMappingGetSubscriber(Subscriber* key)
{
    std::shared_lock<std::shared_timed_mutex> lock(subscriberMtx);
    auto it = subscriberMap.find(key);
    if (it != subscriberMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingAddTopic(Topic* key, dal_topic_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(topicMtx);
    topicMap[key] = value;
}

void EntityMappingRemoveTopic(Topic* key)
{
    std::unique_lock<std::shared_timed_mutex> lock(topicMtx);
    topicMap.erase(key);
}

void EntityMappingUpdateTopic(Topic* key, dal_topic_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(topicMtx);
    topicMap[key] = value;
}

dal_topic_t* EntityMappingGetTopic(Topic* key)
{
    std::shared_lock<std::shared_timed_mutex> lock(topicMtx);
    auto it = topicMap.find(key);
    if (it != topicMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingAddDomainParticipant(DomainParticipant* key, dal_domain_participant_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(domainParticipantMtx);
    domainParticipantMap[key] = value;
}

void EntityMappingRemoveDomainParticipant(DomainParticipant* key)
{
    std::unique_lock<std::shared_timed_mutex> lock(domainParticipantMtx);
    domainParticipantMap.erase(key);
}

void EntityMappingUpdateDomainParticipant(DomainParticipant* key, dal_domain_participant_t* value)
{
    std::unique_lock<std::shared_timed_mutex> lock(domainParticipantMtx);
    domainParticipantMap[key] = value;
}

dal_domain_participant_t* EntityMappingUpdateGetDomainParticipant(DomainParticipant* key)
{
    std::shared_lock<std::shared_timed_mutex> lock(domainParticipantMtx);
    auto it = domainParticipantMap.find(key);
    if (it != domainParticipantMap.end()) {
        return it->second;
    }
    return nullptr;
}