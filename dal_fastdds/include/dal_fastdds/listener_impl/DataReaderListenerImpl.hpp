/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DATAREADER_LISTENER_IMPL_HPP_
#define _DAL_FASTDDS_DATAREADER_LISTENER_IMPL_HPP_

#include "dal/topic.h"
#include "dal/subscriber.h"
#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/converter/StatusConverter.hpp"
#include <fastdds/dds/subscriber/DataReaderListener.hpp>

using namespace eprosima::fastdds::dds;

class DataReaderListenerImpl : public DataReaderListener
{
public:
    explicit DataReaderListenerImpl(dal_datareader_listener_callbacks_t callbacks);
    ~DataReaderListenerImpl() override;

    void on_sample_lost(DataReader* reader, const SampleLostStatus& status) override;

    void on_data_available(DataReader* reader);

    void on_sample_rejected(DataReader* reader, const SampleRejectedStatus& status) override;

    void on_liveliness_changed(DataReader* reader, const LivelinessChangedStatus& status) override;

    void on_requested_deadline_missed(DataReader* reader,
                                      const DeadlineMissedStatus& status) override;

    void on_requested_incompatible_qos(DataReader* reader,
                                       const RequestedIncompatibleQosStatus& status) override;

    void on_subscription_matched(DataReader* reader,
                                 const SubscriptionMatchedStatus& info) override;

    ReferenceCount ref_count_;

private:
    dal_datareader_listener_callbacks_t callbacks_;
};

#endif  // _DAL_FASTDDS_DATAREADER_LISTENER_IMPL_HPP_