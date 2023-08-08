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

#include "dal_fastdds/listener_impl/TopicListenerImpl.hpp"
#include "dal_fastdds/entity_impl/DalTopicImpl.hpp"
#include "dal_fastdds/utils/log.hpp"
#include "dal_fastdds/utils/EntityMappingManager.hpp"

TopicListenerImpl::TopicListenerImpl(dal_topic_listener_callbacks_t callbacks)
    : callbacks_(callbacks)
{
}

TopicListenerImpl::~TopicListenerImpl() {}

void TopicListenerImpl::on_inconsistent_topic(Topic* topic, InconsistentTopicStatus status)
{
    if (callbacks_.on_inconsistent_topic == nullptr)
        return;

    dal_topic_t* dal_topic = EntityMappingManager::GetInstance()->GetTopic(topic);
    if (!dal_topic) {
        LOG_ERROR() << "Topic on_inconsistent_topic - GetTopic failed." << LOG_ENDL;
        return;
    }

    dal_inconsistent_topic_status_t dal_status;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromFastddsToDal(&status,
                                                                                   &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_inconsistent_topic)(dal_topic, &dal_status, data);
}