/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef _DAL_FASTDDS_DBH_WRITER_HPP_
#define _DAL_FASTDDS_DBH_WRITER_HPP_

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>

#include "dal_dmabufheap/DmaBufHeapManager.hpp"
#include "dal_dmabufheap/BufferDescriptorRingBuffer.hpp"
#include "dal_dmabufheap/DbhNotifyMsgDef.hpp"
#include "dal_dmabufheap/FdStrConverter.hpp"
#include "dal_fastdds/listener_impl/DataWriterListenerImpl.hpp"
#include "dal_builtin/msg/dal_dma_buf_heap_send_notify_msg.hpp"
#include "dal_builtin/msg/dal_dma_buf_heap_info.hpp"
#include "dalidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "dal_fastrtps_cpp/type_support_common.hpp"

using namespace dal_dmabufheap;

class DalDbhWriter
{
public:
    DalDbhWriter();
    virtual ~DalDbhWriter();

    bool InitRingBuffer(void* msg);
    bool CheckResize(void* msg);
    uint32_t GetDbhBlockSize(uint32_t msg_size);
    bool SendCloseFdsDbhInfo();

    bool CreateDbhBuiltinEntities();
    virtual bool CreateDbhTopic() = 0;
    virtual bool CreateDbhInfoWriter() = 0;
    virtual bool CreateDbhSendNotifyWriter() = 0;
    virtual bool CreateDbhRecvNotifyReader() = 0;
    virtual bool WriteSendInfoMsg() = 0;
    virtual bool WriteSendNotifyMsg() = 0;
    
    virtual void SetWriteParams(void* params) = 0;

    virtual bool Write(void* msg) = 0;

    std::atomic<bool> is_first_write_{true};
    std::atomic<bool> is_builtin_entities_created_{false};
    const static uint32_t RINGBUFFER_LEN = 5;

public:
    std::string origin_topic_name_;
    void* dds_pub_ = nullptr;
    void* dds_participant_ = nullptr;
    const message_type_support_callbacks_t* msg_ts_callbacks_ = nullptr;
    void* msg_ts_ = nullptr;

    std::string dds_dbh_send_notify_topic_name_;
    void* dds_dbh_send_notify_writer_ = nullptr;
    void* dds_dbh_send_notify_topic_ = nullptr;
    void* dds_dbh_send_notify_writer_listener_ = nullptr;
    void* dds_dbh_send_notify_writer_qos_ = nullptr;
    void* dds_dbh_send_notify_writer_status_mask_ = nullptr;
    dal_builtin::msg::DalDmaBufHeapSendNotifyMsg dbh_send_notify_msg_;
    const message_type_support_callbacks_t* dbh_send_notify_msg_ts_callbacks_ = nullptr;
    

    std::string dds_dbh_recv_notify_topic_name_;
    void* dds_dbh_recv_notify_reader_ = nullptr;
    void* dds_dbh_recv_notify_topic_ = nullptr;
    void* dds_dbh_recv_notify_subscriber_ = nullptr;
    void* dds_dbh_recv_notify_reader_listener_ = nullptr;
    void* dds_dbh_recv_notify_reader_qos_ = nullptr;
    void* dds_dbh_recv_notify_reader_status_mask_ = nullptr;
    const message_type_support_callbacks_t* dbh_recv_notify_msg_ts_callbacks_ = nullptr;

    std::string dds_dbh_info_topic_name_;
    void* dds_dbh_info_writer_ = nullptr;
    void* dds_dbh_info_topic_ = nullptr;
    dal_builtin::msg::DalDmaBufHeapInfo dbh_info_msg_;
    const message_type_support_callbacks_t* dbh_info_ts_callbacks_ = nullptr;

    dal_dmabufheap::BufferDescriptorRingBuffer* ringbuffer_ = nullptr;
    uint32_t estimated_size = 0;
    bool is_debug_print_enabled_ = false;
};

#endif  // _DAL_FASTDDS_DBH_WRITER_HPP_