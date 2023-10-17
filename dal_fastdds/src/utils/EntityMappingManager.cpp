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

#include "dal_fastdds/utils/EntityMappingManager.hpp"


void EntityMappingAddDataReader(DataReader* key, dal_datareader_t* value)
{
    datareaderMap[key] = value;
}

void EntityMappingRemoveDataReader(DataReader* key)
{
    datareaderMap.erase(key);
}

void EntityMappingUpdateDataReader(DataReader* key, dal_datareader_t* value)
{
    datareaderMap[key] = value;
}

dal_datareader_t* EntityMappingGetDataReader(DataReader* key)
{
    auto it = datareaderMap.find(key);
    if (it != datareaderMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingAddDataWriter(DataWriter* key, dal_datawriter_t* value)
{
    datawriterMap[key] = value;
}

void EntityMappingRemoveDataWriter(DataWriter* key)
{
    datawriterMap.erase(key);
}

void EntityMappingUpdateDataWriter(DataWriter* key, dal_datawriter_t* value)
{
    datawriterMap[key] = value;
}

dal_datawriter_t* EntityMappingGetDataWriter(DataWriter* key)
{
    auto it = datawriterMap.find(key);
    if (it != datawriterMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingAddPublisher(Publisher* key, dal_publisher_t* value)
{
    publisherMap[key] = value;
}

void EntityMappingRemovePublisher(Publisher* key)
{
    publisherMap.erase(key);
}

void EntityMappingUpdatePublisher(Publisher* key, dal_publisher_t* value)
{
    publisherMap[key] = value;
}

dal_publisher_t* EntityMappingGetPublisher(Publisher* key)
{
    auto it = publisherMap.find(key);
    if (it != publisherMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingAddSubscriber(Subscriber* key, dal_subscriber_t* value)
{
    subscriberMap[key] = value;
}

void EntityMappingRemoveSubscriber(Subscriber* key)
{
    subscriberMap.erase(key);
}

void EntityMappingUpdateSubscriber(Subscriber* key, dal_subscriber_t* value)
{
    subscriberMap[key] = value;
}

dal_subscriber_t* EntityMappingGetSubscriber(Subscriber* key)
{
    auto it = subscriberMap.find(key);
    if (it != subscriberMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingAddTopic(Topic* key, dal_topic_t* value)
{
    topicMap[key] = value;
}

void EntityMappingRemoveTopic(Topic* key)
{
    topicMap.erase(key);
}

void EntityMappingUpdateTopic(Topic* key, dal_topic_t* value)
{
    topicMap[key] = value;
}

dal_topic_t* EntityMappingGetTopic(Topic* key)
{
    auto it = topicMap.find(key);
    if (it != topicMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingAddDomainParticipant(DomainParticipant* key,
                                                dal_domain_participant_t* value)
{
    domainParticipantMap[key] = value;
}

void EntityMappingRemoveDomainParticipant(DomainParticipant* key)
{
    domainParticipantMap.erase(key);
}

void EntityMappingUpdateDomainParticipant(DomainParticipant* key,
                                                   dal_domain_participant_t* value)
{
    domainParticipantMap[key] = value;
}

dal_domain_participant_t* EntityMappingUpdateGetDomainParticipant(DomainParticipant* key)
{
    auto it = domainParticipantMap.find(key);
    if (it != domainParticipantMap.end()) {
        return it->second;
    }
    return nullptr;
}

void EntityMappingDataReaderLock()
{
    datareaderMtx.lock();
}
void EntityMappingDataReaderUnlock()
{
    datareaderMtx.unlock();
}
bool EntityMappingDataReaderTrylock()
{
    return datareaderMtx.try_lock();
}

void EntityMappingDataWriterLock()
{
    datawriterMtx.lock();
}
void EntityMappingDataWriterUnlock()
{
    datawriterMtx.unlock();
}
bool EntityMappingDataWriterTrylock()
{
    return datawriterMtx.try_lock();
}

void EntityMappingPublisherLock()
{
    publisherMtx.lock();
}
void EntityMappingPublisherUnlock()
{
    publisherMtx.unlock();
}
bool EntityMappingPublisherTrylock()
{
    return publisherMtx.try_lock();
}

void EntityMappingSubscriberLock()
{
    subscriberMtx.lock();
}
void EntityMappingSubscriberUnlock()
{
    subscriberMtx.unlock();
}
bool EntityMappingSubscriberTrylock()
{
    return subscriberMtx.try_lock();
}

void EntityMappingTopicLock()
{
    topicMtx.lock();
}
void EntityMappingTopicUnlock()
{
    topicMtx.unlock();
}
bool EntityMappingTopicTrylock()
{
    return topicMtx.try_lock();
}

void EntityMappingDomainParticipantLock()
{
    domainParticipantMtx.lock();
}
void EntityMappingDomainParticipantUnlock()
{
    domainParticipantMtx.unlock();
}
bool EntityMappingDomainParticipantTrylock()
{
    return domainParticipantMtx.try_lock();
}
