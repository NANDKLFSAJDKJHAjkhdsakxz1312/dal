/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_
#define _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_

#include <atomic>
#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/listener_impl/DataWriterListenerImpl.hpp"
#include "dal_dmabufheap/dmabufheap.hpp"
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>

using namespace eprosima::fastdds::dds;

class DalDataWriterImpl
{
public:
    explicit DalDataWriterImpl(DataWriter* fastdds_datawriter, DataWriterListenerImpl* listener);
    ~DalDataWriterImpl();

    DataWriter*& FastddsDataWriter();
    Publisher*& FastddsPublisher();
    DomainParticipant*& FastddsDomainParticipant();
    void SetFastddsPublisher(Publisher*& publisher);
    void SetFastddsDomainParticipant(DomainParticipant*& participant);

    // used for dmabufheap transfer
    void SetDbhSendNotifyWriterListener(DataWriterListenerImpl* listener);
    void SetDbhSendNotifyWriterQos(DataWriterQos* qos);
    void SetDbhSendNotifyWriterStatusMask(const StatusMask& mask);
    bool CreateDbhBuiltinEntities(const std::string& topic_name);
    DataWriter* GetDbhSendNotifyWriter();
    std::atomic<bool> is_dbh_{false};

private:
    bool CreateDbhTopic(const std::string& topic_name);
    bool CreateDbhSendNotifyWriter();
    bool CreateDbhRecvNotifyReader();

private:
    DataWriterListenerImpl* listener_ = nullptr;
    DataWriter* fastdds_datawriter_ = nullptr;
    Publisher* fastdds_pub_ = nullptr;
    DomainParticipant* fastdds_participant_ = nullptr;

    // used for dmabufheap transfer
    DataWriter* dbh_send_notify_writer_ = nullptr;
    Topic* dbh_send_notify_topic_ = nullptr;
    std::string dbh_send_notify_topic_name_;
    DataWriterListenerImpl* dbh_send_notify_writer_listener_ = nullptr;
    DataWriterQos* dbh_send_notify_writer_qos_ = nullptr;
    StatusMask dbh_send_notify_writer_status_mask_;

    DataReader* dbh_recv_notify_reader_ = nullptr;
    Topic* dbh_recv_notify_topic_ = nullptr;
    Subscriber* dbh_recv_notify_subscriber_ = nullptr;
    std::string dbh_recv_notify_topic_name_;

    dal::DmaBufHeap::Block block_;
};

#endif  // _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_
