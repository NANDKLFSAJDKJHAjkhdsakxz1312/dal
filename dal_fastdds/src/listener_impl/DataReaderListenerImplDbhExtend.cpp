/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal/allocator.h"
#include "dal_fastdds/utils/EntityMappingManager.hpp"
#include "dal_fastdds/listener_impl/DataReaderListenerImplDbhExtend.hpp"
#include "fastdds/dds/core/StackAllocatedSequence.hpp"
#include <fastdds/dds/subscriber/DataReader.hpp>

DataReaderListenerImplDbhExtend::DataReaderListenerImplDbhExtend(
    const message_type_support_callbacks_t* ts_callbacks_,
    dal_dmabufheap::BufferDescriptorRingBuffer* ringbuffer)
    : dbh_recv_notify_msg_ts_callbacks_(ts_callbacks_), ringbuffer_(ringbuffer)
{
}

DataReaderListenerImplDbhExtend::~DataReaderListenerImplDbhExtend() {}

void DataReaderListenerImplDbhExtend::on_data_available(DataReader* reader)
{
    SampleInfoSeq info_seq{1};
    dal_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = &dbh_recv_notify_msg_;
    sdata.impl = dbh_recv_notify_msg_ts_callbacks_;
    eprosima::fastdds::dds::StackAllocatedSequence<void*, 1> data_values;
    const_cast<void**>(data_values.buffer())[0] = &sdata;

    ReturnCode_t ret;
    while (true) {
        ret = reader->take(data_values, info_seq, 1);
        if (ret == ReturnCode_t::RETCODE_NO_DATA) {
            break;
        }

        if (ret == ReturnCode_t::RETCODE_OK) {
            std::cout << "Received data" << std::endl;
            std::cout << "UUID: ";
            for (const auto& byte : dbh_recv_notify_msg_.uuid) {
                std::cout << std::hex << +byte << " ";  // 将每个字节转换为十六进制表示并打印
            }
            std::cout << std::endl;
            if (ringbuffer_) {
                std::lock_guard<std::mutex> lock(ringbuffer_->ringbuffer_mutex_);
                ringbuffer_->DecreaseByUUID(dbh_recv_notify_msg_.uuid.data());
            }

            continue;
            
        }

        std::cerr << "Error reading data from datareader ret = " << ret() << std::endl;
        return;
    }
}
