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

#include "hmw_fastdds/listener_impl/TopicListenerImpl.hpp"
#include "hmw_fastdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_fastdds/utils/log.hpp"
#include "hmw_fastdds/utils/EntityMappingManager.hpp"

TopicListenerImpl::TopicListenerImpl(hmw_topic_listener_callbacks_t callbacks)
    : callbacks_(callbacks)
{
}

TopicListenerImpl::~TopicListenerImpl() {}

void TopicListenerImpl::on_inconsistent_topic(Topic* topic, InconsistentTopicStatus status)
{
    if (callbacks_.on_inconsistent_topic == nullptr)
        return;

    hmw_topic_t* hmw_topic = EntityMappingManager::GetInstance()->GetTopic(topic);
    if (!hmw_topic) {
        LOG_ERROR() << "Topic on_inconsistent_topic - GetTopic failed." << LOG_ENDL;
        return;
    }

    hmw_inconsistent_topic_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromFastddsToHmw(&status,
                                                                                   &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_inconsistent_topic)(hmw_topic, &hmw_status, data);
}