/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_TOPIC_IMPL_HPP_
#define _DAL_FASTDDS_DAL_TOPIC_IMPL_HPP_

#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/listener_impl/TopicListenerImpl.hpp"

using namespace eprosima::fastdds::dds;

class DalTopicImpl
{
public:
    explicit DalTopicImpl(Topic* fastdds_topic, TopicListenerImpl* listener);
    ~DalTopicImpl();

    Topic*& FastddsTopic();
    DomainParticipant*& FastddsDomainParticipant();
    void SetFastddsDomainParticipant(DomainParticipant*& participant);

private:
    TopicListenerImpl* listener_ = nullptr;
    Topic* fastdds_topic_ = nullptr;
    DomainParticipant* fastdds_participant_ = nullptr;
};

#endif  // _DAL_FASTDDS_DAL_TOPIC_IMPL_HPP_