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

#include <unistd.h>
#include <thread>
#include "dal_dmabufheap/entity/DalDbhWriter.hpp"
#include "dal_fastdds/utils/log.hpp"

DalDbhWriter::DalDbhWriter()
{
    dbh_send_notify_msg_.global_fd = -1;
    dbh_send_notify_msg_.offset = 0;
    dbh_send_notify_msg_.mmap_size = 0;
    dbh_send_notify_msg_.msg_size = 0;
    dbh_send_notify_msg_.index = 0;
    estimated_size = 0;
    for (auto& ch : dbh_send_notify_msg_.uuid) {
        ch = 0;
    }

    const char* env_var_value = std::getenv("DAL_DBH_DEBUG");
    if ((env_var_value != nullptr) && (std::atoi(env_var_value) == 1)) {
        is_debug_print_enabled_ = true;
    }

    dds_dbh_send_notify_writer_qos_ = new DataWriterQos();
    dds_dbh_recv_notify_reader_qos_ = new DataReaderQos();
    dds_dbh_send_notify_writer_status_mask_ = new StatusMask(StatusMask::none());
    dds_dbh_recv_notify_reader_status_mask_ = new StatusMask(StatusMask::none());
}

DalDbhWriter::~DalDbhWriter()
{
    if (ringbuffer_) {
        delete ringbuffer_;
    }

    DataWriterQos* writer_qos = static_cast<DataWriterQos*>(dds_dbh_send_notify_writer_qos_);
    delete writer_qos;
    writer_qos = nullptr;

    DataReaderQos* reader_qos = static_cast<DataReaderQos*>(dds_dbh_recv_notify_reader_qos_);
    delete reader_qos;
    reader_qos = nullptr;

    StatusMask* writer_status_mask =
        static_cast<StatusMask*>(dds_dbh_send_notify_writer_status_mask_);
    delete writer_status_mask;
    writer_status_mask = nullptr;

    StatusMask* reader_status_mask =
        static_cast<StatusMask*>(dds_dbh_recv_notify_reader_status_mask_);
    delete reader_status_mask;
    reader_status_mask = nullptr;

    if (dds_dbh_send_notify_writer_listener_) {
        DataWriterListener* writer_listener =
            static_cast<DataWriterListener*>(dds_dbh_send_notify_writer_listener_);
        delete writer_listener;
        dds_dbh_send_notify_writer_listener_ = nullptr;
    }

    if (dds_dbh_recv_notify_reader_listener_) {
        DataReaderListener* reader_listener =
            static_cast<DataReaderListener*>(dds_dbh_recv_notify_reader_listener_);
        delete reader_listener;
        dds_dbh_recv_notify_reader_listener_ = nullptr;
    }
}

bool DalDbhWriter::InitRingBuffer(void* msg)
{
    if (is_first_write_.load()) {
        DmaBufHeapManager* h = DmaBufHeapManager::GetInstance();
        MessageTypeSupport_cpp* ts = reinterpret_cast<MessageTypeSupport_cpp*>(msg_ts_);
        estimated_size = ts->getEstimatedSerializedSize(msg, msg_ts_callbacks_);
        auto block_size = GetDbhBlockSize(estimated_size);
        if (ringbuffer_ == nullptr) {
            ringbuffer_ = new BufferDescriptorRingBuffer(RINGBUFFER_LEN);
        }
        if (!ringbuffer_->Init(block_size)) {
            LOG_ERROR_WITH_LOCATION() << "ringbuffer init failed" << std::endl;
            return false;
        }
        is_first_write_.store(false);
    }
    return true;
}

bool DalDbhWriter::CheckResize(void* msg)
{
    std::lock_guard<std::mutex> lock(ringbuffer_->ringbuffer_mutex_);

    auto& buffer_desc_ = ringbuffer_->buffer_[ringbuffer_->GetWriteIndex()];
    auto& block_tmp_ = ringbuffer_->buffer_[ringbuffer_->GetWriteIndex()].dbh_block_;

    // resize block if msg size is larger than block size.
    DmaBufHeapManager* h = DmaBufHeapManager::GetInstance();
    MessageTypeSupport_cpp* ts = reinterpret_cast<MessageTypeSupport_cpp*>(msg_ts_);
    estimated_size = ts->getEstimatedSerializedSize(msg, msg_ts_callbacks_);
    if (estimated_size > block_tmp_.size) {
        auto block_size = GetDbhBlockSize(estimated_size);
        auto global_fd_removed = block_tmp_.global_fd;
        if (!h->ResizeBlock(block_size, &block_tmp_)) {
            LOG_ERROR_WITH_LOCATION() << "resize block failed" << std::endl;
            return false;
        }

        dbh_info_msg_.event = static_cast<uint32_t>(DbhNotifyMsgDef::RESIZE_INFO);
        dbh_info_msg_.data = std::to_string(global_fd_removed);

        // send info msg.
        if (!WriteSendInfoMsg()) {
            LOG_ERROR_WITH_LOCATION() << "write send info msg failed" << std::endl;
            return false;
        }

        if (is_debug_print_enabled_) {
            std::cout << "[dbh info writer ------>] event: RESIZE_INFO, removed_global_fd = "
                      << global_fd_removed << ", new global_fd = " << block_tmp_.global_fd
                      << std::endl;
        }
    }
    return true;
}

bool DalDbhWriter::CreateDbhBuiltinEntities()
{
    bool ret = CreateDbhTopic() && CreateDbhSendNotifyWriter() && CreateDbhRecvNotifyReader() &&
               CreateDbhInfoWriter();
    if (ret) {
        is_builtin_entities_created_.store(true);
    }

    return ret;
}

bool DalDbhWriter::SendCloseFdsDbhInfo()
{
    if (ringbuffer_ == nullptr) {
        return true;
    }
    {
        std::lock_guard<std::mutex> lock(ringbuffer_->ringbuffer_mutex_);
        std::string fds;
        if (!Fds2Str(ringbuffer_->GetAllGlobalFds(), fds)) {
            LOG_ERROR_WITH_LOCATION() << "ringbuffer fds2str failed" << std::endl;
        }

        dbh_info_msg_.event = static_cast<uint32_t>(DbhNotifyMsgDef::DELETE_FDS);
        dbh_info_msg_.data = fds;

        // send info msg.
        if (!WriteSendInfoMsg()) {
            LOG_ERROR_WITH_LOCATION() << "write send info msg failed" << std::endl;
            return false;
        }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    return true;
}

uint32_t DalDbhWriter::GetDbhBlockSize(uint32_t msg_size)
{
    long page_size = sysconf(_SC_PAGE_SIZE);
    if (page_size == -1) {
        return 0;
    }

    uint32_t num_pages = ((msg_size + page_size) - 1) / page_size;
    return num_pages * page_size;
}