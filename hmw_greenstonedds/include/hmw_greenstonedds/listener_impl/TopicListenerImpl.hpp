/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#ifndef _TOPIC_LISTENER_IMPL_HPP_
#define _TOPIC_LISTENER_IMPL_HPP_

#include "hmw/topic.h"
#include "hmw_greenstonedds/utils/ReferenceCount.hpp"
#include "hmw_greenstonedds/converter/StatusConverter.hpp"
#include <greenstoneDDS/dcps/domain/DomainParticipant.h>
#include <greenstoneDDS/dcps/topic/TopicListener.h>

// TOPIC
class TopicListenerImpl : public dds::topic::TopicListener
{
public:
    explicit TopicListenerImpl(hmw_topic_listener_callbacks_t callbacks);

    ~TopicListenerImpl() override;

    void on_inconsistent_topic(dds::topic::Topic* topic,
                               dds::core::status::InconsistentTopicStatus& status) override;

    ReferenceCount ref_count;

private:
    hmw_topic_listener_callbacks_t callbacks_;
};

#endif  // _TOPIC_LISTENER_IMPL_HPP_