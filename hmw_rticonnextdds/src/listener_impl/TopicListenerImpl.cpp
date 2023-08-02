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

#include "hmw_rticonnextdds/listener_impl/TopicListenerImpl.hpp"
#include "hmw_rticonnextdds/entity_impl/HmwTopicImpl.hpp"
#include "hmw_rticonnextdds/utils/log.hpp"
#include "hmw_rticonnextdds/utils/EntityMappingManager.hpp"

TopicListenerImpl::TopicListenerImpl(hmw_topic_listener_callbacks_t callbacks)
{
    this->callbacks_ = callbacks;
    this->rti_topic_listener_ = new DDS_TopicListener();
    *(this->rti_topic_listener_) = DDS_TopicListener_INITIALIZER;

    if (this->callbacks_.on_inconsistent_topic) {
        this->rti_topic_listener_->on_inconsistent_topic = TopicListenerImpl::on_inconsistent_topic;
    } else {
        this->rti_topic_listener_->on_inconsistent_topic =
            TopicListenerImpl::on_inconsistent_topic_dummy;
    }

    this->rti_topic_listener_->as_listener.listener_data =
        reinterpret_cast<void*>(&this->callbacks_);
}

TopicListenerImpl::~TopicListenerImpl()
{
    if (this->rti_topic_listener_) {
        delete this->rti_topic_listener_;
        this->rti_topic_listener_ = nullptr;
    }
}

DDS_TopicListener* TopicListenerImpl::getListener()
{
    return this->rti_topic_listener_;
}

void TopicListenerImpl::on_inconsistent_topic(void* listener_data,
                                              DDS_Topic* topic,
                                              const DDS_InconsistentTopicStatus* status)
{
    hmw_topic_listener_callbacks_t* callbacks =
        reinterpret_cast<hmw_topic_listener_callbacks_t*>(listener_data);
    if (callbacks->on_inconsistent_topic == nullptr)
        return;

    hmw_topic_t* hmw_topic = EntityMappingManager::GetInstance()->GetTopic(topic);
    if (!hmw_topic) {
        LOG_ERROR() << "Topic on_inconsistent_topic - GetTopic failed." << LOG_ENDL;
        return;
    }

    hmw_inconsistent_topic_status_t hmw_status;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromRtiddsToHmw(status,
                                                                                  &hmw_status);

    void* data = callbacks->data_;
    (callbacks->on_inconsistent_topic)(hmw_topic, &hmw_status, data);
}

void TopicListenerImpl::on_inconsistent_topic_dummy(void* listener_data,
                                                    DDS_Topic* topic,
                                                    const DDS_InconsistentTopicStatus* status)
{
}