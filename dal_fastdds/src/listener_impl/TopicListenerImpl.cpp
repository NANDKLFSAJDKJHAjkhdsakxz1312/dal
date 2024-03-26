/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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

    dal_topic_t* dal_topic = EntityMappingGetTopic(topic);
    if (!dal_topic) {
        return;
    }

    dal_inconsistent_topic_status_t dal_status;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromFastddsToDal(&status,
                                                                                   &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_inconsistent_topic)(dal_topic, &dal_status, data);
}