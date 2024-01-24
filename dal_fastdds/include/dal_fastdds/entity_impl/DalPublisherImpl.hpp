/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_PUBLISHER_IMPL_HPP_
#define _DAL_FASTDDS_DAL_PUBLISHER_IMPL_HPP_

#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/listener_impl/PublisherListenerImpl.hpp"
#include <fastdds/dds/publisher/Publisher.hpp>

using namespace eprosima::fastdds::dds;

class DalPublisherImpl
{
public:
    explicit DalPublisherImpl(Publisher* fastdds_pub, PublisherListenerImpl* listener);
    ~DalPublisherImpl();

    Publisher*& FastddsPublisher();

private:
    PublisherListenerImpl* listener_ = nullptr;
    Publisher* fastdds_pub_ = nullptr;
};

#endif  // _DAL_FASTDDS_DAL_PUBLISHER_IMPL_HPP_