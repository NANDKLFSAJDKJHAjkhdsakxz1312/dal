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

#include "dal_rticonnextdds/entity_impl/DalTopicImpl.hpp"

DalTopicImpl::DalTopicImpl(DDS_Topic *rti_topic, TopicListenerImpl* listener)
{
    this->rti_topic_ = rti_topic;
    this->listener_ = listener;
    if (this->listener_)
        this->listener_->ref_count_.Increase();
}

DalTopicImpl::~DalTopicImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_Topic* DalTopicImpl::RtiddsTopic()
{
    return this->rti_topic_;
}