/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_DAL_TOPIC_IMPL_HPP_
#define _DAL_CYCLONEDDS_DAL_TOPIC_IMPL_HPP_

#include "dds/dds.h"
#include "dal_cyclonedds/utils/ReferenceCount.hpp"
#include "dal_cyclonedds/listener_impl/TopicListenerImpl.hpp"

class DalTopicImpl
{
public:
    explicit DalTopicImpl(dds_entity_t cyclone_topic, TopicListenerImpl* listener);
    ~DalTopicImpl();

    dds_entity_t CycloneddsTopic();

private:
    TopicListenerImpl* listener_ = nullptr;
    dds_entity_t cyclone_topic_ = -1;
};

#endif  // _DAL_CYCLONEDDS_DAL_TOPIC_IMPL_HPP_