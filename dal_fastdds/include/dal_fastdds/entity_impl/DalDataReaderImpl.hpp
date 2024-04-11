/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_
#define _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_

#include <atomic>
#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/listener_impl/DataReaderListenerImpl.hpp"
#include "dal_dmabufheap/dmabufheap.hpp"
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>

using namespace eprosima::fastdds::dds;

class DalDataReaderImpl
{
public:
    explicit DalDataReaderImpl(DataReader* fastdds_datareader, DataReaderListenerImpl* listener);
    ~DalDataReaderImpl();

    DataReader*& FastddsDataReader();
    Subscriber*& FastddsSubscriber();
    DomainParticipant*& FastddsDomainParticipant();
    void SetFastddsSubscriber(Subscriber*& subscriber);
    void SetFastddsDomainParticipant(DomainParticipant*& participant);

    // used for dmabufheap transfer
    void SetDbhSendNotifyReaderListener(DataReaderListenerImpl* listener);
    void SetDbhSendNotifyReaderQos(DataReaderQos* qos);
    void SetDbhSendNotifyReaderStatusMask(const StatusMask& mask);
    bool CreateDbhBuiltinEntities(const std::string& topic_name);
    DataReader* GetDbhSendNotifyReader();
    std::atomic<bool> is_dbh_{false};

private:
    bool CreateDbhTopic(const std::string& topic_name);
    bool CreateDbhSendNotifyReader();
    bool CreateDbhRecvNotifyWriter();

private:
    DataReaderListenerImpl* listener_ = nullptr;
    DataReader* fastdds_datareader_ = nullptr;
    Subscriber* fastdds_sub_ = nullptr;
    DomainParticipant* fastdds_participant_ = nullptr;

    // used for dmabufheap transfer
    DataReader* dbh_send_notify_reader_ = nullptr;
    Topic* dbh_send_notify_topic_ = nullptr;
    std::string dbh_send_notify_topic_name_;
    DataReaderListenerImpl* dbh_send_notify_reader_listener_ = nullptr;
    DataReaderQos* dbh_send_notify_reader_qos_ = nullptr;
    StatusMask dbh_send_notify_reader_status_mask_;

    DataWriter* dbh_recv_notify_writer_ = nullptr;
    Topic* dbh_recv_notify_topic_ = nullptr;
    Publisher* dbh_recv_notify_publisher_ = nullptr;
    std::string dbh_recv_notify_topic_name_;

    dal::DmaBufHeap::Block block_;
};

#endif  // _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_
