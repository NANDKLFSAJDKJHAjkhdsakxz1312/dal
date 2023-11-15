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

#ifndef _DAL_CYCLONEDDS_TOPIC_SERTYPE_MANAGER_HPP_
#define _DAL_CYCLONEDDS_TOPIC_SERTYPE_MANAGER_HPP_

#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include "dds/dds.h"

class TopicSertypeManager
{
protected:
    TopicSertypeManager();
    static TopicSertypeManager* singleton_;

public:
    TopicSertypeManager(TopicSertypeManager& other) = delete;
    void operator=(const TopicSertypeManager&) = delete;
    static TopicSertypeManager* GetInstance();

    // sertype CRUD
    void AddTopicSerType(const dds_entity_t& participant,
                         const std::string& type_name,
                         struct sertype_dal* sertype);
    void RemoveTopicSerType(const dds_entity_t& participant, const std::string& type_name);
    void RemoveTopicSerTypeByTypeName(const std::string& type_name);
    struct sertype_dal* GetTopicSerType(const dds_entity_t& participant,
                                        const std::string& type_name);
    void RemoveParticipant(const dds_entity_t& participant);

    // topic_name CRUD
    void AddTopicName(const dds_entity_t& participant, const std::string& topic_name);
    bool IsTopicNameExist(const dds_entity_t& participant, const std::string& topic_name);
    void RemoveTopicName(const dds_entity_t& participant, const std::string& topic_name);

    //
    void AddTopicInfo(const dds_entity_t& topic,
                      const std::string& topic_name,
                      const std::string& type_name);
    void DeleteTopicInfo(const dds_entity_t& topic);
    std::string GetTopicName(const dds_entity_t& topic);
    std::string GetTypeName(const dds_entity_t& topic);

    // undeleted topic
    void AddEntityToParticipant(const dds_entity_t& participant, const dds_entity_t& entity);
    void RemoveEntityFromParticipant(const dds_entity_t& participant, const dds_entity_t& entity);
    bool IsParticipantEntity(const dds_entity_t& participant, const dds_entity_t& entity);
    bool IsParticipantNoEntity(const dds_entity_t& participant);

private:
    // key: participant, value: <key: type_name, value: sertype>
    std::unordered_map<dds_entity_t, std::unordered_map<std::string, struct sertype_dal*>>
        sertype_map_;

    // key: participant, value: topic_name
    std::unordered_map<dds_entity_t, std::unordered_set<std::string>> topic_map_;

    // key: topic, value: <key: topic_name, value: type_name>
    std::unordered_map<dds_entity_t, std::tuple<std::string, std::string>> topic_info_map_;

    // key: participant, value: set<entity(pub/sub/topic)>
    std::unordered_map<dds_entity_t, std::unordered_set<dds_entity_t>> participant_entities_map_;

    std::mutex mutex_;
};

#endif  // _DAL_CYCLONEDDS_TOPIC_SERTYPE_MANAGER_HPP_