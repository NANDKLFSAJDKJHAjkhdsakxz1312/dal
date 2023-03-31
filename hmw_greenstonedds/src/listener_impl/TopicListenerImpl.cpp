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

#include "hmw_greenstonedds/listener_impl/TopicListenerImpl.hpp"
#include "hmw_greenstonedds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_greenstonedds/utils/log.hpp"

using namespace dds::topic;

TopicListenerImpl::TopicListenerImpl(hmw_topic_listener_callbacks_t callbacks)
    : callbacks_(callbacks)
{
}

TopicListenerImpl::~TopicListenerImpl() {}

void TopicListenerImpl::on_inconsistent_topic(dds::topic::Topic* topic,
                                              dds::core::status::InconsistentTopicStatus& status)
{
    if (callbacks_.on_inconsistent_topic == nullptr)
        return;

    hmw_topic_t hmw_topic;
    hmw_inconsistent_topic_status_t hmw_status;

    HmwTopicImpl* topic_impl = new HmwTopicImpl(topic, nullptr);
    if (!topic_impl) {
        LOG_ERROR() << "HmwTopicImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    hmw_topic.handle_ = topic_impl;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromGsddsToHmw(&status,
                                                                                 &hmw_status);

    void* data = callbacks_.data_;
    (callbacks_.on_inconsistent_topic)(&hmw_topic, &hmw_status, data);
    delete topic_impl;
}