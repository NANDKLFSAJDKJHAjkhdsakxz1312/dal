/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_DAL_TOPIC_IMPL_HPP_
#define _DAL_RTICONNEXTDDS_DAL_TOPIC_IMPL_HPP_

#include "ndds/ndds_c.h"
#include "dal_rticonnextdds/utils/ReferenceCount.hpp"
#include "dal_rticonnextdds/listener_impl/TopicListenerImpl.hpp"

class DalTopicImpl
{
public:
    explicit DalTopicImpl(DDS_Topic *rti_topic, TopicListenerImpl* listener);
    ~DalTopicImpl();

    DDS_Topic *RtiddsTopic();

private:
    TopicListenerImpl* listener_ = nullptr;
    DDS_Topic *rti_topic_ = nullptr;
};

#endif  // _DAL_RTICONNEXTDDS_DAL_TOPIC_IMPL_HPP_