#ifndef _DAL_FASTDDS_ENTITY_MAPPING_MANAGER_HPP_
#define _DAL_FASTDDS_ENTITY_MAPPING_MANAGER_HPP_

#include <mutex>
#include <unordered_map>
#include "dal/topic.h"
#include "dal/publisher.h"
#include "dal/subscriber.h"
#include "dal/domain_participant.h"
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>

using namespace eprosima::fastdds::dds;

static std::unordered_map<DataReader*, dal_datareader_t*> datareaderMap;
static std::unordered_map<DataWriter*, dal_datawriter_t*> datawriterMap;
static std::unordered_map<Publisher*, dal_publisher_t*> publisherMap;
static std::unordered_map<Subscriber*, dal_subscriber_t*> subscriberMap;
static std::unordered_map<Topic*, dal_topic_t*> topicMap;
static std::unordered_map<DomainParticipant*, dal_domain_participant_t*> domainParticipantMap;

static std::mutex datareaderMtx;
static std::mutex datawriterMtx;
static std::mutex publisherMtx;
static std::mutex subscriberMtx;
static std::mutex topicMtx;
static std::mutex domainParticipantMtx;

void EntityMappingDataReaderLock();
void EntityMappingDataReaderUnlock();
bool EntityMappingDataReaderTrylock();
void EntityMappingAddDataReader(DataReader* key, dal_datareader_t* value);
void EntityMappingRemoveDataReader(DataReader* key);
void EntityMappingUpdateDataReader(DataReader* key, dal_datareader_t* value);
dal_datareader_t* EntityMappingGetDataReader(DataReader* key);

void EntityMappingDataWriterLock();
void EntityMappingDataWriterUnlock();
bool EntityMappingDataWriterTrylock();
void EntityMappingAddDataWriter(DataWriter* key, dal_datawriter_t* value);
void EntityMappingRemoveDataWriter(DataWriter* key);
void EntityMappingUpdateDataWriter(DataWriter* key, dal_datawriter_t* value);
dal_datawriter_t* EntityMappingGetDataWriter(DataWriter* key);

void EntityMappingPublisherLock();
void EntityMappingPublisherUnlock();
bool EntityMappingPublisherTrylock();
void EntityMappingAddPublisher(Publisher* key, dal_publisher_t* value);
void EntityMappingRemovePublisher(Publisher* key);
void EntityMappingUpdatePublisher(Publisher* key, dal_publisher_t* value);
dal_publisher_t* EntityMappingGetPublisher(Publisher* key);

void EntityMappingSubscriberLock();
void EntityMappingSubscriberUnlock();
bool EntityMappingSubscriberTrylock();
void EntityMappingAddSubscriber(Subscriber* key, dal_subscriber_t* value);
void EntityMappingRemoveSubscriber(Subscriber* key);
void EntityMappingUpdateSubscriber(Subscriber* key, dal_subscriber_t* value);
dal_subscriber_t* EntityMappingGetSubscriber(Subscriber* key);

void EntityMappingTopicLock();
void EntityMappingTopicUnlock();
bool EntityMappingTopicTrylock();
void EntityMappingAddTopic(Topic* key, dal_topic_t* value);
void EntityMappingRemoveTopic(Topic* key);
void EntityMappingUpdateTopic(Topic* key, dal_topic_t* value);
dal_topic_t* EntityMappingGetTopic(Topic* key);

void EntityMappingDomainParticipantLock();
void EntityMappingDomainParticipantUnlock();
bool EntityMappingDomainParticipantTrylock();
void EntityMappingAddDomainParticipant(DomainParticipant* key, dal_domain_participant_t* value);
void EntityMappingRemoveDomainParticipant(DomainParticipant* key);
void EntityMappingUpdateDomainParticipant(DomainParticipant* key, dal_domain_participant_t* value);
dal_domain_participant_t* EntityMappingUpdateGetDomainParticipant(DomainParticipant* key);

#endif  // _DAL_FASTDDS_ENTITY_MAPPING_MANAGER_HPP_