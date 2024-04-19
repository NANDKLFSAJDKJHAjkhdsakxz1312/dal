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

#include "dal_rticonnextdds/entity_impl/DalSubscriberImpl.hpp"

DalSubscriberImpl::DalSubscriberImpl(DDS_Subscriber *rti_sub, SubscriberListenerImpl* listener)
{
    this->rti_sub_ = rti_sub;
    this->listener_ = listener;
    if (this->listener_)
        this->listener_->ref_count_.Increase();
}

DalSubscriberImpl::~DalSubscriberImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_Subscriber* DalSubscriberImpl::RtiddsSubscriber()
{
    return this->rti_sub_;
}