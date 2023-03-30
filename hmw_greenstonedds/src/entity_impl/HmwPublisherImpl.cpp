/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#include "hmw_greenstonedds/entity_impl/HmwPublisherImpl.hpp"

using namespace dds::pub;

HmwPublisherImpl::HmwPublisherImpl(dds::pub::Publisher* gsdds_pub,
                                   PublisherListenerImpl* listener)
{
    gsdds_pub_ = gsdds_pub;
    listener_ = listener;
    if (listener_)
        listener_->ref_count.Increase();
}

HmwPublisherImpl::~HmwPublisherImpl()
{
    if (listener_)
        listener_->ref_count.Decrease();
}

Publisher*& HmwPublisherImpl::GsddsPublisher()
{
    return gsdds_pub_;
}