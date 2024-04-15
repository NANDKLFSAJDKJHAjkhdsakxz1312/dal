/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_
#define _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_

#include "dal_fastdds/listener_impl/DataWriterListenerImpl.hpp"
#include "dal_fastdds/dbh/DalDbhWriter.hpp"

#include <fastdds/dds/publisher/DataWriter.hpp>

using namespace eprosima::fastdds::dds;

class DalDataWriterImpl
{
public:
    explicit DalDataWriterImpl(DataWriter* fastdds_datawriter, DataWriterListenerImpl* listener);
    ~DalDataWriterImpl();

    DataWriter*& FastddsDataWriter();
    void SetFastddsDataWriter(DataWriter* fastdds_datawriter);

    // used for dmabufheap transfer
    DalDbhWriter* dbh_writer_ = nullptr;

private:
    DataWriterListenerImpl* listener_ = nullptr;
    DataWriter* fastdds_datawriter_ = nullptr;
    // Publisher* fastdds_pub_ = nullptr;
    // DomainParticipant* fastdds_participant_ = nullptr;
    // const message_type_support_callbacks_t* msg_ts_callbacks_ = nullptr;
    // MessageTypeSupport_cpp* msg_ts_ = nullptr;

    // // used for dmabufheap transfer
    // DataWriter* dbh_send_notify_writer_ = nullptr;
    // Topic* dbh_send_notify_topic_ = nullptr;
    // std::string dbh_send_notify_topic_name_;
    // DataWriterListenerImpl* dbh_send_notify_writer_listener_ = nullptr;
    // DataWriterQos* dbh_send_notify_writer_qos_ = nullptr;
    // StatusMask dbh_send_notify_writer_status_mask_;
    // dal_builtin::msg::DalDmaBufHeapSendNotifyMsg dbh_send_notify_msg_;
    // const message_type_support_callbacks_t* dbh_send_notify_msg_ts_callbacks_ = nullptr;

    

    // DataReader* dbh_recv_notify_reader_ = nullptr;
    // Topic* dbh_recv_notify_topic_ = nullptr;
    // Subscriber* dbh_recv_notify_subscriber_ = nullptr;
    // std::string dbh_recv_notify_topic_name_;

    // dal::DmaBufHeap::Block* block_;
};

#endif  // _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_
