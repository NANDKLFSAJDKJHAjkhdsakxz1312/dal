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

#ifndef _DAL_CYCLONEDDS_TOPIC_DESCRIPTOR_MANAGER_HPP_
#define _DAL_CYCLONEDDS_TOPIC_DESCRIPTOR_MANAGER_HPP_

#include <mutex>
#include <string>
#include <unordered_map>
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

    void AddTopic(const dds_entity_t& participant, const std::string& type_name,
                             struct sertype_rmw* sertype);
    void RemoveTopic(const dds_entity_t& participant, const std::string& type_name);
    void RemoveTopicByTypeName(const std::string& type_name);
    struct sertype_rmw* GetTopic(const dds_entity_t& participant, const std::string& type_name);
    void RemoveParticipant(const dds_entity_t& participant);

private:
    std::unordered_map<dds_entity_t, std::unordered_map<std::string, struct sertype_rmw*>> map_;
    std::mutex mutex_;
};

#endif  // _DAL_CYCLONEDDS_TOPIC_DESCRIPTOR_MANAGER_HPP_