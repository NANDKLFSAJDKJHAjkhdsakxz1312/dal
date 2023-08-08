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

#include "dal_cyclonedds/listener_impl/TopicListenerImpl.hpp"
#include "dal_cyclonedds/entity_impl/DalTopicImpl.hpp"
#include "dal_cyclonedds/utils/log.hpp"

static void on_inconsistent_topic(dds_entity_t topic, 
    const dds_inconsistent_topic_status_t status, void* arg)
{
    dal_topic_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<dal_topic_listener_callbacks_t*>(arg);
    if (callbacks_->on_inconsistent_topic == nullptr)
        return;

    dal_topic_t dal_topic;
    dal_inconsistent_topic_status_t dal_status;

    DalTopicImpl* topic_impl = new DalTopicImpl(topic, nullptr);
    if (!topic_impl) {
        LOG_ERROR() << "DalTopicImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_topic.handle_ = topic_impl;
    StatusConverter::GetInstance()->ConvertInconsistentTopicStatusFromCycloneddsToDal(&status,
                                                                                    &dal_status);

    void* data = callbacks_->data_;
    (callbacks_->on_inconsistent_topic)(&dal_topic, &dal_status, data);
    delete topic_impl;
}

TopicListenerImpl::TopicListenerImpl(dal_topic_listener_callbacks_t callbacks)
    : callbacks_(callbacks) {}

TopicListenerImpl::~TopicListenerImpl()
{
    // c_listener release while participant is releasing.
}

dds_listener_t* TopicListenerImpl::CycloneDDSListener()
{
    if (c_listener_ == nullptr) {
        try {
            c_listener_ = dds_create_listener(NULL);
        }
        catch(...) {
            std::cout << "bug" << '\n';
        }
    }
    dds_lset_inconsistent_topic_arg(c_listener_, on_inconsistent_topic, &callbacks_, true);
    return c_listener_;
}