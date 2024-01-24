/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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