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

#ifndef _PUBLISHER_LISTENER_IMPL_HPP_
#define _PUBLISHER_LISTENER_IMPL_HPP_

#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw_greenstonedds/utils/ReferenceCount.hpp"
#include "hmw_greenstonedds/converter/StatusConverter.hpp"
#include <greenstoneDDS/dcps/pub/PublisherListener.h>

class PublisherListenerImpl : public dds::pub::PublisherListener
{
public:
    typedef dds::pub::DataWriter *DataWriter_out;
public:
    explicit PublisherListenerImpl(
        hmw_publisher_listener_callbacks_t callbacks);

    ~PublisherListenerImpl() override;

    void on_offered_deadline_missed(
        DataWriter_out dataWriter,
        const dds::core::status::OfferedDeadlineMissedStatus& status) override;

    void on_offered_incompatible_qos(
        DataWriter_out writer,
        const dds::core::status::OfferedIncompatibleQosStatus&  status) override;

    void on_liveliness_lost(
            DataWriter_out dataWriter, 
            dds::core::status::LivelinessLostStatus &status
    ) override;

    void on_publication_matched(
            DataWriter_out writer,
            const dds::core::status::PublicationMatchedStatus& status
    ) override;

    ReferenceCount ref_count;

private:
    hmw_publisher_listener_callbacks_t callbacks_;
};

#endif  // _PUBLISHER_LISTENER_IMPL_HPP_