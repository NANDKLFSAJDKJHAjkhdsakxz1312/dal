/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_DAL_SUBSCRIBER_IMPL_HPP_
#define _DAL_CYCLONEDDS_DAL_SUBSCRIBER_IMPL_HPP_

#include "dds/dds.h"
#include "dal_cyclonedds/utils/ReferenceCount.hpp"
#include "dal_cyclonedds/listener_impl/SubscriberListenerImpl.hpp"

class DalSubscriberImpl
{
public:
    explicit DalSubscriberImpl(dds_entity_t cyclone_sub, SubscriberListenerImpl* listener);
    ~DalSubscriberImpl();

    dds_entity_t CycloneddsSubscriber();

private:
    SubscriberListenerImpl* listener_ = nullptr;
    dds_entity_t cyclone_sub_ = -1;
};

#endif  // _DAL_CYCLONEDDS_DAL_SUBSCRIBER_IMPL_HPP_