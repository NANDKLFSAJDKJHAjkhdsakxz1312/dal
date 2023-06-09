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

#ifndef _HMW_RTICONNEXTDDS_DATAREADER_LISTENER_IMPL_HPP_
#define _HMW_RTICONNEXTDDS_DATAREADER_LISTENER_IMPL_HPP_

#include "ndds/ndds_cpp.h"
#include "hmw/topic.h"
#include "hmw/subscriber.h"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"
#include "hmw_rticonnextdds/converter/StatusConverter.hpp"

class DataReaderListenerImpl : public DDSDataReaderListener
{
public:
    DataReaderListenerImpl(hmw_datareader_listener_callbacks_t callbacks);
    ~DataReaderListenerImpl();

    ReferenceCount ref_count_;

    virtual void on_requested_deadline_missed(DDSDataReader* reader, 
        const DDS_RequestedDeadlineMissedStatus& status);

    virtual void on_liveliness_changed(DDSDataReader* reader,
        const DDS_LivelinessChangedStatus& status);

    virtual void on_requested_incompatible_qos(DDSDataReader* reader,
        const DDS_RequestedIncompatibleQosStatus& status);

    virtual void on_sample_rejected(DDSDataReader* reader, 
        const DDS_SampleRejectedStatus& status);

    virtual void on_data_available(DDSDataReader* reader);

    virtual void on_sample_lost(DDSDataReader* reader,
        const DDS_SampleLostStatus& status);
        
    virtual void on_subscription_matched(DDSDataReader* reader,
        const DDS_SubscriptionMatchedStatus& status);

private:
    hmw_datareader_listener_callbacks_t callbacks_;
};

#endif  // _HMW_RTICONNEXTDDS_DATAREADER_LISTENER_IMPL_HPP_