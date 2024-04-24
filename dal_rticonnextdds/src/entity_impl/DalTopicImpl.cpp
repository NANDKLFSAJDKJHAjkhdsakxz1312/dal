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

#include "dal_rticonnextdds/entity_impl/DalTopicImpl.hpp"

DalTopicImpl::DalTopicImpl(DDS_Topic *rti_topic, TopicListenerImpl* listener)
{
    this->rti_topic_ = rti_topic;
    this->listener_ = listener;
    if (this->listener_)
        this->listener_->ref_count_.Increase();
}

DalTopicImpl::~DalTopicImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_Topic* DalTopicImpl::RtiddsTopic()
{
    return this->rti_topic_;
}