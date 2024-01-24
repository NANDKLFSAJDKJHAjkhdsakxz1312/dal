/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_TOPIC_LISTENER_IMPL_HPP_
#define _DAL_RTICONNEXTDDS_TOPIC_LISTENER_IMPL_HPP_

#include "ndds/ndds_c.h"
#include "dal/topic.h"
#include "dal_rticonnextdds/utils/ReferenceCount.hpp"
#include "dal_rticonnextdds/converter/StatusConverter.hpp"

class TopicListenerImpl
{
public:
    TopicListenerImpl(dal_topic_listener_callbacks_t callbacks);
    ~TopicListenerImpl();

    ReferenceCount ref_count_;

    DDS_TopicListener* getListener();

    static void on_inconsistent_topic(void* listener_data,
                                      DDS_Topic* topic,
                                      const DDS_InconsistentTopicStatus* status);

    static void on_inconsistent_topic_dummy(void* listener_data,
                                            DDS_Topic* topic,
                                            const DDS_InconsistentTopicStatus* status);

private:
    dal_topic_listener_callbacks_t callbacks_;
    DDS_TopicListener* rti_topic_listener_ = nullptr;
};

#endif  // _DAL_RTICONNEXTDDS_TOPIC_LISTENER_IMPL_HPP_