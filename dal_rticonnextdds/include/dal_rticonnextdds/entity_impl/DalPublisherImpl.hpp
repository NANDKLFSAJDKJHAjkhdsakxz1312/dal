/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_DAL_PUBLISHER_IMPL_HPP_
#define _DAL_RTICONNEXTDDS_DAL_PUBLISHER_IMPL_HPP_

#include "ndds/ndds_c.h"
#include "dal_rticonnextdds/utils/ReferenceCount.hpp"
#include "dal_rticonnextdds/listener_impl/PublisherListenerImpl.hpp"

class DalPublisherImpl
{
public:
    explicit DalPublisherImpl(DDS_Publisher *rti_pub, PublisherListenerImpl* listener);
    ~DalPublisherImpl();

    DDS_Publisher *RtiddsPublisher();

private:
    PublisherListenerImpl* listener_ = nullptr;
    DDS_Publisher *rti_pub_ = nullptr;
};

#endif  // _DAL_RTICONNEXTDDS_DAL_PUBLISHER_IMPL_HPP_