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

#ifndef _DAL_CYCLONEDDS_DAL_PUBLISHER_IMPL_HPP_
#define _DAL_CYCLONEDDS_DAL_PUBLISHER_IMPL_HPP_

#include "dds/dds.h"
#include "dal_cyclonedds/utils/ReferenceCount.hpp"
#include "dal_cyclonedds/listener_impl/PublisherListenerImpl.hpp"

class DalPublisherImpl
{
public:
    explicit DalPublisherImpl(dds_entity_t cyclone_pub, PublisherListenerImpl* listener);
    ~DalPublisherImpl();

    dds_entity_t CycloneddsPublisher();

private:
    PublisherListenerImpl* listener_ = nullptr;
    dds_entity_t cyclone_pub_ = -1;
};

#endif  // _DAL_CYCLONEDDS_DAL_PUBLISHER_IMPL_HPP_