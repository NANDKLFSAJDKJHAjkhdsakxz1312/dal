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

#include "ndds/ndds_c.h"
// #include "ndds/ndds_cpp.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"

class PublisherListenerImpl
{
public:
    PublisherListenerImpl(hmw_publisher_listener_callbacks_t callbacks);
    ~PublisherListenerImpl();

    ReferenceCount ref_count_;

    DDS_PublisherListener* getListener();

    static void on_offered_deadline_missed(void* listener_data,
                                           DDS_DataWriter* writer,
                                           const DDS_OfferedDeadlineMissedStatus* status);

    static void on_liveliness_lost(void* listener_data,
                                   DDS_DataWriter* writer,
                                   const DDS_LivelinessLostStatus* status);

    static void on_offered_incompatible_qos(void* listener_data,
                                            DDS_DataWriter* writer,
                                            const DDS_OfferedIncompatibleQosStatus* status);

    static void on_publication_matched(void* listener_data,
                                       DDS_DataWriter* writer,
                                       const DDS_PublicationMatchedStatus* status);

    static void on_offered_deadline_missed_dummy(void* listener_data,
                                                 DDS_DataWriter* writer,
                                                 const DDS_OfferedDeadlineMissedStatus* status);

    static void on_liveliness_lost_dummy(void* listener_data,
                                         DDS_DataWriter* writer,
                                         const DDS_LivelinessLostStatus* status);

    static void on_offered_incompatible_qos_dummy(void* listener_data,
                                                  DDS_DataWriter* writer,
                                                  const DDS_OfferedIncompatibleQosStatus* status);

    static void on_publication_matched_dummy(void* listener_data,
                                             DDS_DataWriter* writer,
                                             const DDS_PublicationMatchedStatus* status);

private:
    hmw_publisher_listener_callbacks_t callbacks_;
    DDS_PublisherListener* rti_pub_listener_ = nullptr;
};

#endif  // _HMW_RTICONNEXTDDS_PUBLISHER_LISTENER_IMPL_HPP_