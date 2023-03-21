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

#ifndef _HMW_FASTDDS_DATAWRITER_LISTENER_IMPL_HPP_
#define _HMW_FASTDDS_DATAWRITER_LISTENER_IMPL_HPP_

#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw_fastdds//utils/ReferenceCount.hpp"
#include "hmw_fastdds/converter/StatusConverter.hpp"
#include <fastdds/dds/publisher/DataWriterListener.hpp>

using namespace eprosima::fastdds::dds;

class DataWriterListenerImpl : public DataWriterListener
{
public:
    explicit DataWriterListenerImpl(hmw_datawriter_listener_callbacks_t callbacks);

    ~DataWriterListenerImpl() override;

    void on_liveliness_lost(DataWriter* writer, const LivelinessLostStatus& status) override;

    void on_offered_deadline_missed(DataWriter* writer,
                                    const OfferedDeadlineMissedStatus& status) override;

    void on_offered_incompatible_qos(DataWriter* writer,
                                     const OfferedIncompatibleQosStatus& status) override;

    void on_publication_matched(DataWriter* writer, const PublicationMatchedStatus& info) override;

    ReferenceCount ref_count;

private:
    hmw_datawriter_listener_callbacks_t callbacks_;
};

#endif  // _HMW_FASTDDS_DATAWRITER_LISTENER_IMPL_HPP_