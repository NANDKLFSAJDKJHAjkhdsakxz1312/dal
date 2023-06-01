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

#ifndef _HMW_CYCLONEDDS_TOPIC_DESCRIPTOR_MANAGER_HPP_
#define _HMW_CYCLONEDDS_TOPIC_DESCRIPTOR_MANAGER_HPP_

#include <mutex>
#include <string>
#include <unordered_map>
#include "cyclonedds/dds/dds.h"

class TopicDescriptorManager
{
protected:
    TopicDescriptorManager();
    static TopicDescriptorManager* singleton_;

public:
    TopicDescriptorManager(TopicDescriptorManager& other) = delete;
    void operator=(const TopicDescriptorManager&) = delete;
    static TopicDescriptorManager* GetInstance();

    void AddTopic(const dds_entity_t& participant, const std::string& type_name,
                             dds_topic_descriptor_t* descriptor_ptr);
    void RemoveTopic(const dds_entity_t& participant, const std::string& type_name);
    void RemoveTopicByTypeName(const std::string& type_name);
    dds_topic_descriptor_t* GetTopic(const dds_entity_t& participant, const std::string& type_name);
    void RemoveParticipant(const dds_entity_t& participant);

private:
    std::unordered_map<dds_entity_t, std::unordered_map<std::string, dds_topic_descriptor_t*>> map_;
    std::mutex mutex_;
};

#endif  // _HMW_CYCLONEDDS_TOPIC_DESCRIPTOR_MANAGER_HPP_