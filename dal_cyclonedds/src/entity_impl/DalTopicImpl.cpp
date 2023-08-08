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

#include "dal_cyclonedds/entity_impl/DalTopicImpl.hpp"

DalTopicImpl::DalTopicImpl(dds_entity_t cyclone_topic, TopicListenerImpl* listener)
{
    cyclone_topic_ = cyclone_topic;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalTopicImpl::~DalTopicImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

dds_entity_t DalTopicImpl::CycloneddsTopic()
{
    return cyclone_topic_;
}