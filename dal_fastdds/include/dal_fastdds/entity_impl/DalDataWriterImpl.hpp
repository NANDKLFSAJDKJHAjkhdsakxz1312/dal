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
    bool CreateDbhBuiltinEntities(const std::string& topic_name);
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
    DataReader* dbh_recv_notify_reader_ = nullptr;
    Topic* dbh_send_notify_topic_ = nullptr;
    Topic* dbh_recv_notify_topic_ = nullptr;
    dal::DmaBufHeap::Block block_;
    std::string dbh_send_notify_topic_name_;
    std::string dbh_recv_notify_topic_name_;

};

#endif  // _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_
