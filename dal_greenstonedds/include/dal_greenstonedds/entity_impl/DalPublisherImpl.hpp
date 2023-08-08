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

#ifndef _DAL_PUBLISHER_IMPL_HPP_
#define _DAL_PUBLISHER_IMPL_HPP_

#include "dal_greenstonedds/utils/ReferenceCount.hpp"
#include "dal_greenstonedds/listener_impl/PublisherListenerImpl.hpp"
#include <greenstoneDDS/dcps/pub/Publisher.h>

class DalPublisherImpl
{
public:
    explicit DalPublisherImpl(dds::pub::Publisher* gsdds_pub, PublisherListenerImpl* listener);
    ~DalPublisherImpl();

    dds::pub::Publisher*& GsddsPublisher();

private:
    PublisherListenerImpl* listener_ = nullptr;
    dds::pub::Publisher* gsdds_pub_ = nullptr;
};

#endif  // _DAL_PUBLISHER_IMPL_HPP_