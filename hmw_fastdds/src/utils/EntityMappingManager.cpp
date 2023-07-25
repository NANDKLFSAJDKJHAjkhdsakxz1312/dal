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

#include "hmw_fastdds/utils/EntityMappingManager.hpp"

EntityMappingManager* EntityMappingManager::GetInstance() {
    static EntityMappingManager instance;
    return &instance;
}
void EntityMappingManager::AddDataReader(DataReader* key, hmw_datareader_t* value) {
    std::lock_guard<std::mutex> lock(datareaderMtx);
    datareaderMap[key] = value;
}

void EntityMappingManager::RemoveDataReader(DataReader* key) {
    std::lock_guard<std::mutex> lock(datareaderMtx);
    datareaderMap.erase(key);
}

void EntityMappingManager::UpdateDataReader(DataReader* key, hmw_datareader_t* value) {
    std::lock_guard<std::mutex> lock(datareaderMtx);
    datareaderMap[key] = value;
}

hmw_datareader_t* EntityMappingManager::GetDataReader(DataReader* key) {
    std::lock_guard<std::mutex> lock(datareaderMtx);
    auto it = datareaderMap.find(key);
    if (it != datareaderMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingManager::AddDataWriter(DataWriter* key, hmw_datawriter_t* value) {
    std::lock_guard<std::mutex> lock(datawriterMtx);
    datawriterMap[key] = value;
}

void EntityMappingManager::RemoveDataWriter(DataWriter* key) {
    std::lock_guard<std::mutex> lock(datawriterMtx);
    datawriterMap.erase(key);
}

void EntityMappingManager::UpdateDataWriter(DataWriter* key, hmw_datawriter_t* value) {
    std::lock_guard<std::mutex> lock(datawriterMtx);
    datawriterMap[key] = value;
}

hmw_datawriter_t* EntityMappingManager::GetDataWriter(DataWriter* key) {
    std::lock_guard<std::mutex> lock(datawriterMtx);
    auto it = datawriterMap.find(key);
    if (it != datawriterMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingManager::AddPublisher(Publisher* key, hmw_publisher_t* value) {
    std::lock_guard<std::mutex> lock(publisherMtx);
    publisherMap[key] = value;
}

void EntityMappingManager::RemovePublisher(Publisher* key) {
    std::lock_guard<std::mutex> lock(publisherMtx);
    publisherMap.erase(key);
}

void EntityMappingManager::UpdatePublisher(Publisher* key, hmw_publisher_t* value) {
    std::lock_guard<std::mutex> lock(publisherMtx);
    publisherMap[key] = value;
}

hmw_publisher_t* EntityMappingManager::GetPublisher(Publisher* key) {
    std::lock_guard<std::mutex> lock(publisherMtx);
    auto it = publisherMap.find(key);
    if (it != publisherMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingManager::AddSubscriber(Subscriber* key, hmw_subscriber_t* value) {
    std::lock_guard<std::mutex> lock(subscriberMtx);
    subscriberMap[key] = value;
}

void EntityMappingManager::RemoveSubscriber(Subscriber* key) {
    std::lock_guard<std::mutex> lock(subscriberMtx);
    subscriberMap.erase(key);
}

void EntityMappingManager::UpdateSubscriber(Subscriber* key, hmw_subscriber_t* value) {
    std::lock_guard<std::mutex> lock(subscriberMtx);
    subscriberMap[key] = value;
}

hmw_subscriber_t* EntityMappingManager::GetSubscriber(Subscriber* key) {
    std::lock_guard<std::mutex> lock(subscriberMtx);
    auto it = subscriberMap.find(key);
    if (it != subscriberMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingManager::AddTopic(Topic* key, hmw_topic_t* value) {
    std::lock_guard<std::mutex> lock(topicMtx);
    topicMap[key] = value;
}

void EntityMappingManager::RemoveTopic(Topic* key) {
    std::lock_guard<std::mutex> lock(topicMtx);
    topicMap.erase(key);
}

void EntityMappingManager::UpdateTopic(Topic* key, hmw_topic_t* value) {
    std::lock_guard<std::mutex> lock(topicMtx);
    topicMap[key] = value;
}

hmw_topic_t* EntityMappingManager::GetTopic(Topic* key) {
    std::lock_guard<std::mutex> lock(topicMtx);
    auto it = topicMap.find(key);
    if (it != topicMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingManager::AddDomainParticipant(DomainParticipant* key, hmw_domain_participant_t* value) {
    std::lock_guard<std::mutex> lock(domainParticipantMtx);
    domainParticipantMap[key] = value;
}

void EntityMappingManager::RemoveDomainParticipant(DomainParticipant* key) {
    std::lock_guard<std::mutex> lock(domainParticipantMtx);
    domainParticipantMap.erase(key);
}

void EntityMappingManager::UpdateDomainParticipant(DomainParticipant* key, hmw_domain_participant_t* value) {
    std::lock_guard<std::mutex> lock(domainParticipantMtx);
    domainParticipantMap[key] = value;
}

hmw_domain_participant_t* EntityMappingManager::GetDomainParticipant(DomainParticipant* key) {
    std::lock_guard<std::mutex> lock(domainParticipantMtx);
    auto it = domainParticipantMap.find(key);
    if (it != domainParticipantMap.end()) {
        return it->second;
    }
    return nullptr;
}