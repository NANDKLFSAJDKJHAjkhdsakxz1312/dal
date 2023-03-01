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
#include "hmw_fastdds//utils/ReferenceCount.hpp"
#include "hmw_fastdds/converter/StatusConverter.hpp"

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/topic/TopicListener.hpp>

using namespace eprosima::fastdds::dds;

// TOPIC
class TopicListenerImpl : public TopicListener
{
public:
    explicit TopicListenerImpl(hmw_topic_listener_callbacks_t callbacks);

    ~TopicListenerImpl() override;

    void on_inconsistent_topic(Topic* topic,
                               InconsistentTopicStatus status) override;

    ReferenceCount ref_count;

private:
    hmw_topic_listener_callbacks_t callbacks_;
};

#endif  // _TOPIC_LISTENER_IMPL_HPP_