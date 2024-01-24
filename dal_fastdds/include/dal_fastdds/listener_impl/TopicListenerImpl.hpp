/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_TOPIC_LISTENER_IMPL_HPP_
#define _DAL_FASTDDS_TOPIC_LISTENER_IMPL_HPP_

#include "dal/topic.h"
#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/converter/StatusConverter.hpp"

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/topic/TopicListener.hpp>

using namespace eprosima::fastdds::dds;

class TopicListenerImpl : public TopicListener
{
public:
    explicit TopicListenerImpl(dal_topic_listener_callbacks_t callbacks);
    ~TopicListenerImpl() override;

    void on_inconsistent_topic(Topic* topic, InconsistentTopicStatus status) override;

    ReferenceCount ref_count_;

private:
    dal_topic_listener_callbacks_t callbacks_;
};

#endif  // _DAL_FASTDDS_TOPIC_LISTENER_IMPL_HPP_