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

#ifndef _DAL_RTICONNEXTDDS_DAL_SUBSCRIBER_IMPL_HPP_
#define _DAL_RTICONNEXTDDS_DAL_SUBSCRIBER_IMPL_HPP_

#include "ndds/ndds_c.h"
#include "dal_rticonnextdds/utils/ReferenceCount.hpp"
#include "dal_rticonnextdds/listener_impl/SubscriberListenerImpl.hpp"

class DalSubscriberImpl
{
public:
    explicit DalSubscriberImpl(DDS_Subscriber *rti_sub, SubscriberListenerImpl* listener);
    ~DalSubscriberImpl();

    DDS_Subscriber* RtiddsSubscriber();

private:
    SubscriberListenerImpl* listener_ = nullptr;
    DDS_Subscriber *rti_sub_ = nullptr;
};

#endif  // _DAL_RTICONNEXTDDS_DAL_SUBSCRIBER_IMPL_HPP_