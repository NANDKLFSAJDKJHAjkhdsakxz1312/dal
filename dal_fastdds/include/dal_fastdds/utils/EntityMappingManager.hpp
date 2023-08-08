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

class EntityMappingManager {
public:
    static EntityMappingManager* GetInstance();

    void AddDataReader(DataReader* key, dal_datareader_t* value);
    void RemoveDataReader(DataReader* key);
    void UpdateDataReader(DataReader* key, dal_datareader_t* value);
    dal_datareader_t* GetDataReader(DataReader* key);
    
    void AddDataWriter(DataWriter* key, dal_datawriter_t* value);
    void RemoveDataWriter(DataWriter* key);
    void UpdateDataWriter(DataWriter* key, dal_datawriter_t* value);
    dal_datawriter_t* GetDataWriter(DataWriter* key);

    void AddPublisher(Publisher* key, dal_publisher_t* value);
    void RemovePublisher(Publisher* key);
    void UpdatePublisher(Publisher* key, dal_publisher_t* value);
    dal_publisher_t* GetPublisher(Publisher* key);

    void AddSubscriber(Subscriber* key, dal_subscriber_t* value);
    void RemoveSubscriber(Subscriber* key);
    void UpdateSubscriber(Subscriber* key, dal_subscriber_t* value);
    dal_subscriber_t* GetSubscriber(Subscriber* key);

    void AddTopic(Topic* key, dal_topic_t* value);
    void RemoveTopic(Topic* key);
    void UpdateTopic(Topic* key, dal_topic_t* value);
    dal_topic_t* GetTopic(Topic* key);

    void AddDomainParticipant(DomainParticipant* key, dal_domain_participant_t* value);
    void RemoveDomainParticipant(DomainParticipant* key);
    void UpdateDomainParticipant(DomainParticipant* key, dal_domain_participant_t* value);
    dal_domain_participant_t* GetDomainParticipant(DomainParticipant* key);

private:
    EntityMappingManager() = default;
    ~EntityMappingManager() = default;
    EntityMappingManager(const EntityMappingManager&) = delete;
    EntityMappingManager& operator=(const EntityMappingManager&) = delete;

    std::unordered_map<DataReader*, dal_datareader_t*> datareaderMap;
    std::unordered_map<DataWriter*, dal_datawriter_t*> datawriterMap;
    std::unordered_map<Publisher*, dal_publisher_t*> publisherMap;
    std::unordered_map<Subscriber*, dal_subscriber_t*> subscriberMap;
    std::unordered_map<Topic*, dal_topic_t*> topicMap;
    std::unordered_map<DomainParticipant*, dal_domain_participant_t*> domainParticipantMap;

    std::mutex datareaderMtx;
    std::mutex datawriterMtx;
    std::mutex publisherMtx;
    std::mutex subscriberMtx;
    std::mutex topicMtx;
    std::mutex domainParticipantMtx;
};

#endif // _DAL_FASTDDS_ENTITY_MAPPING_MANAGER_HPP_