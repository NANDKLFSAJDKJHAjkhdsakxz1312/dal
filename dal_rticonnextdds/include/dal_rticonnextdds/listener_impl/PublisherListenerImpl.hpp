/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef _DAL_RTICONNEXTDDS_PUBLISHER_LISTENER_IMPL_HPP_
#define _DAL_RTICONNEXTDDS_PUBLISHER_LISTENER_IMPL_HPP_

#include "ndds/ndds_c.h"
#include "dal/topic.h"
#include "dal/publisher.h"
#include "dal_rticonnextdds/utils/ReferenceCount.hpp"
#include "dal_rticonnextdds/converter/StatusConverter.hpp"

class PublisherListenerImpl
{
public:
    PublisherListenerImpl(dal_publisher_listener_callbacks_t callbacks);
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
    dal_publisher_listener_callbacks_t callbacks_;
    DDS_PublisherListener* rti_pub_listener_ = nullptr;
};

#endif  // _DAL_RTICONNEXTDDS_PUBLISHER_LISTENER_IMPL_HPP_