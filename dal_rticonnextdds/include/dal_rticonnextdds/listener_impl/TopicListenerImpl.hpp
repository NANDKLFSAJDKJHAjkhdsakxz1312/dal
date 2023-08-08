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

#ifndef _DAL_RTICONNEXTDDS_TOPIC_LISTENER_IMPL_HPP_
#define _DAL_RTICONNEXTDDS_TOPIC_LISTENER_IMPL_HPP_

#include "ndds/ndds_c.h"
#include "dal/topic.h"
#include "dal_rticonnextdds/utils/ReferenceCount.hpp"
#include "dal_rticonnextdds/converter/StatusConverter.hpp"

class TopicListenerImpl
{
public:
    TopicListenerImpl(dal_topic_listener_callbacks_t callbacks);
    ~TopicListenerImpl();

    ReferenceCount ref_count_;

    DDS_TopicListener* getListener();

    static void on_inconsistent_topic(void* listener_data,
                                      DDS_Topic* topic,
                                      const DDS_InconsistentTopicStatus* status);

    static void on_inconsistent_topic_dummy(void* listener_data,
                                            DDS_Topic* topic,
                                            const DDS_InconsistentTopicStatus* status);

private:
    dal_topic_listener_callbacks_t callbacks_;
    DDS_TopicListener* rti_topic_listener_ = nullptr;
};

#endif  // _DAL_RTICONNEXTDDS_TOPIC_LISTENER_IMPL_HPP_