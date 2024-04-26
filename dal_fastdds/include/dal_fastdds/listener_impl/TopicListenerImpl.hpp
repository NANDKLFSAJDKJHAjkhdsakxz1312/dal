/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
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