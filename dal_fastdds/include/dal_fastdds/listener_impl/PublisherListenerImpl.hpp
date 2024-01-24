/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_PUBLISHER_LISTENER_IMPL_HPP_
#define _DAL_FASTDDS_PUBLISHER_LISTENER_IMPL_HPP_

#include "dal/topic.h"
#include "dal/publisher.h"
#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/converter/StatusConverter.hpp"
#include <fastdds/dds/publisher/PublisherListener.hpp>

using namespace eprosima::fastdds::dds;

class PublisherListenerImpl : public PublisherListener
{
public:
    explicit PublisherListenerImpl(dal_publisher_listener_callbacks_t callbacks);
    ~PublisherListenerImpl() override;

    void on_offered_deadline_missed(DataWriter* writer,
                                    const OfferedDeadlineMissedStatus& status) override;

    void on_offered_incompatible_qos(DataWriter* writer,
                                     const OfferedIncompatibleQosStatus& status) override;

    void on_liveliness_lost(DataWriter* writer, const LivelinessLostStatus& status) override;

    void on_publication_matched(DataWriter* writer, const PublicationMatchedStatus& info) override;

    ReferenceCount ref_count_;

private:
    dal_publisher_listener_callbacks_t callbacks_;
};

#endif  // _DAL_FASTDDS_PUBLISHER_LISTENER_IMPL_HPP_