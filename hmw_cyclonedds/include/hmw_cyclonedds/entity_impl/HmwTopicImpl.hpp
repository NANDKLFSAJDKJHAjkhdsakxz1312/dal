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

#ifndef _HMW_CYCLONEDDS_HMW_TOPIC_IMPL_HPP_
#define _HMW_CYCLONEDDS_HMW_TOPIC_IMPL_HPP_

#include "cyclonedds/dds/dds.h"
#include "hmw_cyclonedds/utils/ReferenceCount.hpp"
#include "hmw_cyclonedds/listener_impl/TopicListenerImpl.hpp"

class HmwTopicImpl
{
public:
    explicit HmwTopicImpl(dds_entity_t cyclone_topic, TopicListenerImpl* listener);
    ~HmwTopicImpl();

    dds_entity_t CycloneddsTopic();

private:
    TopicListenerImpl* listener_ = nullptr;
    dds_entity_t cyclone_topic_ = -1;
};

#endif  // _HMW_CYCLONEDDS_HMW_TOPIC_IMPL_HPP_