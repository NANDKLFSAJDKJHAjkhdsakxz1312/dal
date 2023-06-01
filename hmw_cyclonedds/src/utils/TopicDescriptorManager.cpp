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

#include "hmw_cyclonedds/utils/TopicDescriptorManager.hpp"

TopicDescriptorManager* TopicDescriptorManager::singleton_ = nullptr;

TopicDescriptorManager::TopicDescriptorManager() {}

TopicDescriptorManager* TopicDescriptorManager::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new TopicDescriptorManager();
    }
    return singleton_;
}

void TopicDescriptorManager::AddTopic(const dds_entity_t& participant, const std::string& type_name,
                             dds_topic_descriptor_t* descriptor_ptr)
{
    std::lock_guard<std::mutex> lkg(mutex_);
    if (map_.find(participant) == map_.end()) {
        map_.insert({participant, std::unordered_map<std::string, dds_topic_descriptor_t*>()});
    }
    map_[participant][type_name] = descriptor_ptr;
}

void TopicDescriptorManager::RemoveTopic(const dds_entity_t& participant, const std::string& type_name)
{
    std::lock_guard<std::mutex> lkg(mutex_);
    if (map_.find(participant) != map_.end()) {
        map_[participant].erase(type_name);
    }
}

void TopicDescriptorManager::RemoveTopicByTypeName(const std::string& type_name)
{
    std::lock_guard<std::mutex> lkg(mutex_);
    for (auto& item : map_) {
        if (item.second.find(type_name) != item.second.end()) {
            item.second.erase(type_name);
        }
    }
}

dds_topic_descriptor_t* TopicDescriptorManager::GetTopic(const dds_entity_t& participant, const std::string& type_name)
{
    std::lock_guard<std::mutex> lkg(mutex_);
    if (map_.find(participant) != map_.end()) {
        if (map_[participant].find(type_name) != map_[participant].end()) {
            return map_[participant][type_name];
        }
    }
    return nullptr;
}

void TopicDescriptorManager::RemoveParticipant(const dds_entity_t& participant)
{
    std::lock_guard<std::mutex> lkg(mutex_);
    if (map_.find(participant) != map_.end()) {
        map_[participant].clear();
        map_.erase(participant);
    }
}
