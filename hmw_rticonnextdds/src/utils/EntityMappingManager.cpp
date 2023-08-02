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

#include "hmw_rticonnextdds/utils/EntityMappingManager.hpp"

EntityMappingManager* EntityMappingManager::GetInstance() {
    static EntityMappingManager instance;
    return &instance;
}
void EntityMappingManager::AddDataReader(DDS_DataReader* key, hmw_datareader_t* value) {
    std::lock_guard<std::mutex> lock(datareaderMtx);
    datareaderMap[key] = value;
}

void EntityMappingManager::RemoveDataReader(DDS_DataReader* key) {
    std::lock_guard<std::mutex> lock(datareaderMtx);
    datareaderMap.erase(key);
}

void EntityMappingManager::UpdateDataReader(DDS_DataReader* key, hmw_datareader_t* value) {
    std::lock_guard<std::mutex> lock(datareaderMtx);
    datareaderMap[key] = value;
}

hmw_datareader_t* EntityMappingManager::GetDataReader(DDS_DataReader* key) {
    std::lock_guard<std::mutex> lock(datareaderMtx);
    auto it = datareaderMap.find(key);
    if (it != datareaderMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingManager::AddDataWriter(DDS_DataWriter* key, hmw_datawriter_t* value) {
    std::lock_guard<std::mutex> lock(datawriterMtx);
    datawriterMap[key] = value;
}

void EntityMappingManager::RemoveDataWriter(DDS_DataWriter* key) {
    std::lock_guard<std::mutex> lock(datawriterMtx);
    datawriterMap.erase(key);
}

void EntityMappingManager::UpdateDataWriter(DDS_DataWriter* key, hmw_datawriter_t* value) {
    std::lock_guard<std::mutex> lock(datawriterMtx);
    datawriterMap[key] = value;
}

hmw_datawriter_t* EntityMappingManager::GetDataWriter(DDS_DataWriter* key) {
    std::lock_guard<std::mutex> lock(datawriterMtx);
    auto it = datawriterMap.find(key);
    if (it != datawriterMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingManager::AddPublisher(DDS_Publisher* key, hmw_publisher_t* value) {
    std::lock_guard<std::mutex> lock(publisherMtx);
    publisherMap[key] = value;
}

void EntityMappingManager::RemovePublisher(DDS_Publisher* key) {
    std::lock_guard<std::mutex> lock(publisherMtx);
    publisherMap.erase(key);
}

void EntityMappingManager::UpdatePublisher(DDS_Publisher* key, hmw_publisher_t* value) {
    std::lock_guard<std::mutex> lock(publisherMtx);
    publisherMap[key] = value;
}

hmw_publisher_t* EntityMappingManager::GetPublisher(DDS_Publisher* key) {
    std::lock_guard<std::mutex> lock(publisherMtx);
    auto it = publisherMap.find(key);
    if (it != publisherMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingManager::AddSubscriber(DDS_Subscriber* key, hmw_subscriber_t* value) {
    std::lock_guard<std::mutex> lock(subscriberMtx);
    subscriberMap[key] = value;
}

void EntityMappingManager::RemoveSubscriber(DDS_Subscriber* key) {
    std::lock_guard<std::mutex> lock(subscriberMtx);
    subscriberMap.erase(key);
}

void EntityMappingManager::UpdateSubscriber(DDS_Subscriber* key, hmw_subscriber_t* value) {
    std::lock_guard<std::mutex> lock(subscriberMtx);
    subscriberMap[key] = value;
}

hmw_subscriber_t* EntityMappingManager::GetSubscriber(DDS_Subscriber* key) {
    std::lock_guard<std::mutex> lock(subscriberMtx);
    auto it = subscriberMap.find(key);
    if (it != subscriberMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingManager::AddTopic(DDS_Topic* key, hmw_topic_t* value) {
    std::lock_guard<std::mutex> lock(topicMtx);
    topicMap[key] = value;
}

void EntityMappingManager::RemoveTopic(DDS_Topic* key) {
    std::lock_guard<std::mutex> lock(topicMtx);
    topicMap.erase(key);
}

void EntityMappingManager::UpdateTopic(DDS_Topic* key, hmw_topic_t* value) {
    std::lock_guard<std::mutex> lock(topicMtx);
    topicMap[key] = value;
}

hmw_topic_t* EntityMappingManager::GetTopic(DDS_Topic* key) {
    std::lock_guard<std::mutex> lock(topicMtx);
    auto it = topicMap.find(key);
    if (it != topicMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingManager::AddDomainParticipant(DDS_DomainParticipant* key, hmw_domain_participant_t* value) {
    std::lock_guard<std::mutex> lock(domainParticipantMtx);
    domainParticipantMap[key] = value;
}

void EntityMappingManager::RemoveDomainParticipant(DDS_DomainParticipant* key) {
    std::lock_guard<std::mutex> lock(domainParticipantMtx);
    domainParticipantMap.erase(key);
}

void EntityMappingManager::UpdateDomainParticipant(DDS_DomainParticipant* key, hmw_domain_participant_t* value) {
    std::lock_guard<std::mutex> lock(domainParticipantMtx);
    domainParticipantMap[key] = value;
}

hmw_domain_participant_t* EntityMappingManager::GetDomainParticipant(DDS_DomainParticipant* key) {
    std::lock_guard<std::mutex> lock(domainParticipantMtx);
    auto it = domainParticipantMap.find(key);
    if (it != domainParticipantMap.end()) {
        return it->second;
    }
    return nullptr;
}