#ifndef _HMW_RTICONNEXT_ENTITY_MAPPING_MANAGER_HPP_
#define _HMW_RTICONNEXT_ENTITY_MAPPING_MANAGER_HPP_

#include <mutex>
#include <unordered_map>
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"
#include "hmw/domain_participant.h"
#include "ndds/ndds_c.h"

class EntityMappingManager {
public:
    static EntityMappingManager* GetInstance();

    void AddDataReader(DDS_DataReader* key, hmw_datareader_t* value);
    void RemoveDataReader(DDS_DataReader* key);
    void UpdateDataReader(DDS_DataReader* key, hmw_datareader_t* value);
    hmw_datareader_t* GetDataReader(DDS_DataReader* key);
    
    void AddDataWriter(DDS_DataWriter* key, hmw_datawriter_t* value);
    void RemoveDataWriter(DDS_DataWriter* key);
    void UpdateDataWriter(DDS_DataWriter* key, hmw_datawriter_t* value);
    hmw_datawriter_t* GetDataWriter(DDS_DataWriter* key);

    void AddPublisher(DDS_Publisher* key, hmw_publisher_t* value);
    void RemovePublisher(DDS_Publisher* key);
    void UpdatePublisher(DDS_Publisher* key, hmw_publisher_t* value);
    hmw_publisher_t* GetPublisher(DDS_Publisher* key);

    void AddSubscriber(DDS_Subscriber* key, hmw_subscriber_t* value);
    void RemoveSubscriber(DDS_Subscriber* key);
    void UpdateSubscriber(DDS_Subscriber* key, hmw_subscriber_t* value);
    hmw_subscriber_t* GetSubscriber(DDS_Subscriber* key);

    void AddTopic(DDS_Topic* key, hmw_topic_t* value);
    void RemoveTopic(DDS_Topic* key);
    void UpdateTopic(DDS_Topic* key, hmw_topic_t* value);
    hmw_topic_t* GetTopic(DDS_Topic* key);

    void AddDomainParticipant(DDS_DomainParticipant* key, hmw_domain_participant_t* value);
    void RemoveDomainParticipant(DDS_DomainParticipant* key);
    void UpdateDomainParticipant(DDS_DomainParticipant* key, hmw_domain_participant_t* value);
    hmw_domain_participant_t* GetDomainParticipant(DDS_DomainParticipant* key);

private:
    EntityMappingManager() = default;
    ~EntityMappingManager() = default;
    EntityMappingManager(const EntityMappingManager&) = delete;
    EntityMappingManager& operator=(const EntityMappingManager&) = delete;

    std::unordered_map<DDS_DataReader*, hmw_datareader_t*> datareaderMap;
    std::unordered_map<DDS_DataWriter*, hmw_datawriter_t*> datawriterMap;
    std::unordered_map<DDS_Publisher*, hmw_publisher_t*> publisherMap;
    std::unordered_map<DDS_Subscriber*, hmw_subscriber_t*> subscriberMap;
    std::unordered_map<DDS_Topic*, hmw_topic_t*> topicMap;
    std::unordered_map<DDS_DomainParticipant*, hmw_domain_participant_t*> domainParticipantMap;

    std::mutex datareaderMtx;
    std::mutex datawriterMtx;
    std::mutex publisherMtx;
    std::mutex subscriberMtx;
    std::mutex topicMtx;
    std::mutex domainParticipantMtx;
};

#endif // _HMW_RTICONNEXT_ENTITY_MAPPING_MANAGER_HPP_