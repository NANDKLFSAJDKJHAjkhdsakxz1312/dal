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

#include "dal_builtin/msg/dal_dma_buf_heap_send_notify_msg.hpp"
#include "dal_fastrtps_cpp/type_support_common.hpp"
#include "dalidl_typesupport_fastrtps_cpp/message_type_support.h"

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
    void SetTypeSupport(const void* ts);
    bool CreateDbhBuiltinEntities(const std::string& topic_name);
    DataReader* GetDbhSendNotifyReader();
    bool RecvDbhSendNotifyMsg(eprosima::fastdds::dds::SampleInfoSeq& info_seq);
    void ParseDbhSendNotifyMsg();
    bool GetMsgFromDbhBlock(void* msg);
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
    const message_type_support_callbacks_t* msg_ts_callbacks_ = nullptr;
    MessageTypeSupport_cpp* msg_ts_ = nullptr;

    // used for dmabufheap transfer
    DataReader* dbh_send_notify_reader_ = nullptr;
    Topic* dbh_send_notify_topic_ = nullptr;
    std::string dbh_send_notify_topic_name_;
    DataReaderListenerImpl* dbh_send_notify_reader_listener_ = nullptr;
    DataReaderQos* dbh_send_notify_reader_qos_ = nullptr;
    StatusMask dbh_send_notify_reader_status_mask_;
    dal_builtin::msg::DalDmaBufHeapSendNotifyMsg dbh_send_notify_msg_;
    const message_type_support_callbacks_t* dbh_send_notify_msg_ts_callbacks_ = nullptr;

    int32_t dbh_send_notify_global_fd = -1;
    uint32_t dbh_send_notify_offset = 0;
    uint32_t dbh_send_notify_mmap_size = 0;
    uint32_t dbh_send_notify_msg_size = 0;
    uint32_t dbh_send_notify_index = 0;
    uint8_t dbh_send_notify_uuid[8] = {0};

    DataWriter* dbh_recv_notify_writer_ = nullptr;
    Topic* dbh_recv_notify_topic_ = nullptr;
    Publisher* dbh_recv_notify_publisher_ = nullptr;
    std::string dbh_recv_notify_topic_name_;

    dal::DmaBufHeap::Block* block_;
};

#endif  // _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_
