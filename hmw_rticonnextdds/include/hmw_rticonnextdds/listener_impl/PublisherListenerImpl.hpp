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

#ifndef _HMW_RTICONNEXTDDS_PUBLISHER_LISTENER_IMPL_HPP_
#define _HMW_RTICONNEXTDDS_PUBLISHER_LISTENER_IMPL_HPP_

#include "ndds/ndds_cpp.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"

class PublisherListenerImpl : public DDSPublisherListener
{
public:
    PublisherListenerImpl(hmw_publisher_listener_callbacks_t callbacks);
    ~PublisherListenerImpl();

    ReferenceCount ref_count_;
    DDS_PublisherListener* RtiddsListener();

    virtual void on_offered_deadline_missed(DDSDataWriter* writer, 
        const DDS_OfferedDeadlineMissedStatus& status) override;

    virtual void on_liveliness_lost(DDSDataWriter* writer, 
        const DDS_LivelinessLostStatus& status) override;

    virtual void on_offered_incompatible_qos(DDSDataWriter* writer, 
        const DDS_OfferedIncompatibleQosStatus& status) override;

    virtual void on_publication_matched(DDSDataWriter* writer, 
        const DDS_PublicationMatchedStatus& status) override;

private:
    hmw_publisher_listener_callbacks_t callbacks_;
    DDS_PublisherListener* rti_listener_ = nullptr;
};

#endif  // _HMW_RTICONNEXTDDS_PUBLISHER_LISTENER_IMPL_HPP_