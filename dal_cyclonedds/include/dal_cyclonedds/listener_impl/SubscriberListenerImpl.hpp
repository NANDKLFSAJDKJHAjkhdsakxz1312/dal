/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_SUBSCRIBER_LISTENER_IMPL_HPP_
#define _DAL_CYCLONEDDS_SUBSCRIBER_LISTENER_IMPL_HPP_

#include "dds/dds.h"
#include "dal/topic.h"
#include "dal/subscriber.h"
#include "dal_cyclonedds/utils/ReferenceCount.hpp"
#include "dal_cyclonedds/converter/StatusConverter.hpp"

class SubscriberListenerImpl
{
public:
    SubscriberListenerImpl(dal_subscriber_listener_callbacks_t callbacks);
    ~SubscriberListenerImpl();

    ReferenceCount ref_count_;
    dds_listener_t* CycloneDDSListener();

private:
    dal_subscriber_listener_callbacks_t callbacks_;
    dds_listener_t *c_listener_ = nullptr;
};

#endif  // _DAL_CYCLONEDDS_SUBSCRIBER_LISTENER_IMPL_HPP_c_listener_;