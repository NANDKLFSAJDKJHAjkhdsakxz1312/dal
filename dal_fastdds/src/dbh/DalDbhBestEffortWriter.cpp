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

#include "dal_fastdds/dbh/DalDbhBestEffortWriter.hpp"
#include "dal_dmabufheap/DmaBufHeapManager.hpp"
#include "dal_dmabufheap/DbhNotifyMsgDef.hpp"
#include "dal_utils/MD5Helper.hpp"
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>


DalDbhBestEffortWriter::DalDbhBestEffortWriter() {}

DalDbhBestEffortWriter::~DalDbhBestEffortWriter()
{
    if (!SendCloseFdsDbhInfo()) {
        std::cerr << "[DalDbhBestEffortWriter::~DalDbhBestEffortWriter] SendCloseFdsDbhInfo failed"
                  << std::endl;
    }
    if (ringbuffer_) {
        delete ringbuffer_;
    }
}

bool DalDbhBestEffortWriter::CreateDbhSendNotifyWriter()
{
    DataWriterQos f_qos;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;
    f_qos.durability().kind = VOLATILE_DURABILITY_QOS;

#ifdef DAL_FASTDDS_DATA_SHARING_DISABLED
    f_qos.data_sharing().off();
#endif

    std::cout << "DalDbhBestEffortWriter::CreateDbhSendNotifyWriter" << std::endl;
    dbh_send_notify_writer_ = fastdds_pub_->create_datawriter(dbh_send_notify_topic_,
                                                              f_qos,
                                                              dbh_send_notify_writer_listener_,
                                                              dbh_send_notify_writer_status_mask_);
    if (dbh_send_notify_writer_) {
        return true;
    }
    return false;
}

bool DalDbhBestEffortWriter::CreateDbhRecvNotifyReader()
{
    return true;
}

bool DalDbhBestEffortWriter::Write(void* msg)
{
    if (!InitRingBuffer(msg)) {
        std::cerr << "[DalDbhBestEffortWriter::Write] init ring buffer failed." << std::endl;
    }

    if (!CheckResize(msg)) {
        std::cerr << "[DalDbhBestEffortWriter::Write] check resize failed." << std::endl;
    }

    {
        std::lock_guard<std::mutex> lock(ringbuffer_->ringbuffer_mutex_);

        // serialize msg to block with extra copy.
        auto& buffer_desc_ = ringbuffer_->buffer_[ringbuffer_->GetWriteIndex()];
        auto& block_tmp_ = ringbuffer_->buffer_[ringbuffer_->GetWriteIndex()].dbh_block_;
        
        eprosima::fastrtps::rtps::SerializedPayload_t payload;
        payload.max_size = block_tmp_.size;
        payload.data = reinterpret_cast<uint8_t*>(block_tmp_.ptr);
        eprosima::fastcdr::FastBuffer fastbuffer(reinterpret_cast<char*>(payload.data),
                                                 payload.max_size);
        eprosima::fastcdr::Cdr ser(
            fastbuffer, eprosima::fastcdr::Cdr::DEFAULT_ENDIAN, eprosima::fastcdr::Cdr::DDS_CDR);
        if (msg_ts_->serializeROSmessage(msg, ser, msg_ts_callbacks_)) {
            payload.encapsulation =
                ser.endianness() == eprosima::fastcdr::Cdr::BIG_ENDIANNESS ? CDR_BE : CDR_LE;
            payload.length = (uint32_t)ser.getSerializedDataLength();
        } else {
            std::cout << "serializeROSmessage failed." << std::endl;
        }

        if (is_debug_print_enabled_) {
            dal_utils::PrintMD5(payload.data, estimated_size);
        }

        // sync
        DmaBufHeapManager* h = DmaBufHeapManager::GetInstance();
        h->SyncBlockWriteMode(&block_tmp_);

        // avoid segment fault when SerializedPayload_t destructor is called.
        payload.data = nullptr;

        // set send notify msg.
        dbh_send_notify_msg_.msg_size = estimated_size;
        dbh_send_notify_msg_.global_fd = block_tmp_.global_fd;
        dbh_send_notify_msg_.mmap_size = block_tmp_.size;

        // send send notify msg.
        InstanceHandle_t f_handle;
        dal_fastrtps_shared_cpp::SerializedData sdata;
        sdata.is_cdr_buffer = false;
        sdata.data = static_cast<void*>(&dbh_send_notify_msg_);
        sdata.impl = dbh_send_notify_msg_ts_callbacks_;

        if (DAL_RETCODE_OK != dbh_send_notify_writer_->write(&sdata, f_handle)) {
            return false;
        }

        // for debug
        if (is_debug_print_enabled_) {
            std::cout << "[dbh send notify writer ------>]" << std::dec
                      << "  topic = " << dbh_send_notify_topic_name_
                      << ", global_fd = " << dbh_send_notify_msg_.global_fd
                      << ", mmap_size = " << dbh_send_notify_msg_.mmap_size
                      << ", msg_size = " << dbh_send_notify_msg_.msg_size
                      << ", index = " << dbh_send_notify_msg_.index << std::endl;
        }

        ringbuffer_->writer_p_++;
    }

    return true;
}
