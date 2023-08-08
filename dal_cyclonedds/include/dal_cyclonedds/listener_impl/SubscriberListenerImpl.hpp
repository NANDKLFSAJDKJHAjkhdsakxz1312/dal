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

#ifndef _DAL_CYCLONEDDS_SUBSCRIBER_LISTENER_IMPL_HPP_
#define _DAL_CYCLONEDDS_SUBSCRIBER_LISTENER_IMPL_HPP_

#include "dds/dds.h"
#include "dal/topic.h"
#include "dal/subscriber.h"
#include "dal_cyclonedds/utils/ReferenceCount.hpp"
#include "dal_cyclonedds/converter/StatusConverter.hpp"

class SubscriberListenerImpl
{
public:
    SubscriberListenerImpl(dal_subscriber_listener_callbacks_t callbacks);
    ~SubscriberListenerImpl();

    ReferenceCount ref_count_;
    dds_listener_t* CycloneDDSListener();

private:
    dal_subscriber_listener_callbacks_t callbacks_;
    dds_listener_t *c_listener_ = nullptr;
};

#endif  // _DAL_CYCLONEDDS_SUBSCRIBER_LISTENER_IMPL_HPP_c_listener_;