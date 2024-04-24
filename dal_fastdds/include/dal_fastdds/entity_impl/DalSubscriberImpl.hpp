/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_SUBSCRIBER_IMPL_HPP_
#define _DAL_FASTDDS_DAL_SUBSCRIBER_IMPL_HPP_

#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/listener_impl/SubscriberListenerImpl.hpp"
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>

using namespace eprosima::fastdds::dds;

class DalSubscriberImpl
{
public:
    explicit DalSubscriberImpl(Subscriber* fastdds_sub, SubscriberListenerImpl* listener);
    ~DalSubscriberImpl();

    Subscriber*& FastddsSubscriber();
    DomainParticipant*& FastddsDomainParticipant();
    void SetFastddsDomainParticipant(DomainParticipant*& participant);

private:
    SubscriberListenerImpl* listener_ = nullptr;
    Subscriber* fastdds_sub_ = nullptr;
    DomainParticipant* fastdds_participant_ = nullptr;
};

#endif  // _DAL_FASTDDS_DAL_SUBSCRIBER_IMPL_HPP_