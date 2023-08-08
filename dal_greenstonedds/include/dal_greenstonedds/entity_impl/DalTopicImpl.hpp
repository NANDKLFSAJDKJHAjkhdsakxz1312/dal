/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
*/

#ifndef _DAL_TOPIC_IMPL_HPP_
#define _DAL_TOPIC_IMPL_HPP_

#include "dal_greenstonedds/utils/ReferenceCount.hpp"
#include "dal_greenstonedds/listener_impl/TopicListenerImpl.hpp"

using namespace dds::topic;

class DalTopicImpl
{
public:
    explicit DalTopicImpl(Topic* gsdds_topic, TopicListenerImpl* listener);
    ~DalTopicImpl();

    Topic*& GsddsTopic();

private:
    TopicListenerImpl* listener_ = nullptr;
    Topic* gsdds_topic_ = nullptr;
};

#endif  // _DAL_TOPIC_IMPL_HPP_