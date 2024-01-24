/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_DAL_SUBSCRIBER_IMPL_HPP_
#define _DAL_RTICONNEXTDDS_DAL_SUBSCRIBER_IMPL_HPP_

#include "ndds/ndds_c.h"
#include "dal_rticonnextdds/utils/ReferenceCount.hpp"
#include "dal_rticonnextdds/listener_impl/SubscriberListenerImpl.hpp"

class DalSubscriberImpl
{
public:
    explicit DalSubscriberImpl(DDS_Subscriber *rti_sub, SubscriberListenerImpl* listener);
    ~DalSubscriberImpl();

    DDS_Subscriber* RtiddsSubscriber();

private:
    SubscriberListenerImpl* listener_ = nullptr;
    DDS_Subscriber *rti_sub_ = nullptr;
};

#endif  // _DAL_RTICONNEXTDDS_DAL_SUBSCRIBER_IMPL_HPP_