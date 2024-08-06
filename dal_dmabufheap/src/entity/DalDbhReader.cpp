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

#include "dal_dmabufheap/entity/DalDbhReader.hpp"
#include "dal_fastdds/utils/Uuid.hpp"
#include "dal_fastdds/utils/log.hpp"
#include <fastdds/dds/subscriber/DataReader.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>

DalDbhReader::DalDbhReader()
{
    const char* env_var_value = std::getenv("DAL_DBH_DEBUG");
    if ((env_var_value != nullptr) && (std::atoi(env_var_value) == 1)) {
        is_debug_print_enabled_ = true;
    }

    dds_dbh_recv_notify_writer_qos_ = new DataWriterQos();
    dds_dbh_send_notify_reader_qos_ = new DataReaderQos();
    dds_dbh_send_notify_reader_status_mask_ = new StatusMask(StatusMask::none());
    dds_dbh_recv_notify_writer_status_mask_ = new StatusMask(StatusMask::none());
}

DalDbhReader::~DalDbhReader()
{
    try {
        DmaBufHeapManager* h = DmaBufHeapManager::GetInstance();
        for (const auto& pair : block_map_) {
            auto block_ = pair.second;
            if ((block_ != nullptr) && (block_->global_fd != -1)) {
                h->DestroyBlock(block_);
            }
        }

        DataWriterQos* writer_qos = static_cast<DataWriterQos*>(dds_dbh_recv_notify_writer_qos_);
        delete writer_qos;
        writer_qos = nullptr;

        DataReaderQos* reader_qos = static_cast<DataReaderQos*>(dds_dbh_send_notify_reader_qos_);
        delete reader_qos;
        reader_qos = nullptr;

        StatusMask* writer_status_mask =
            static_cast<StatusMask*>(dds_dbh_recv_notify_writer_status_mask_);
        delete writer_status_mask;
        writer_status_mask = nullptr;

        StatusMask* reader_status_mask =
            static_cast<StatusMask*>(dds_dbh_send_notify_reader_status_mask_);
        delete reader_status_mask;
        reader_status_mask = nullptr;
    } catch (const std::exception& e) {
        LOG_ERROR_WITH_LOCATION() << "Exception: " << e.what() << std::endl;
    }
}

bool DalDbhReader::CreateDbhBuiltinEntities()
{
    bool ret = CreateDbhTopic() && CreateDbhSendNotifyReader() && CreateDbhRecvNotifyWriter() &&
               CreateDbhInfoReader();
    if (ret) {
        is_builtin_entities_created_.store(true);
    }

    return ret;
}

DmaBufHeapManager::Block* DalDbhReader::GetDbhBlockFromMap(int32_t global_fd, uint32_t mmap_size)
{
    std::lock_guard<std::mutex> lkg(block_map_mutex_);

    DmaBufHeapManager::Block* curr_block_ = nullptr;
    DmaBufHeapManager* h = DmaBufHeapManager::GetInstance();

    if (block_map_.find(global_fd) != block_map_.end()) {
        curr_block_ = block_map_[global_fd];
        return curr_block_;
    }

    curr_block_ = new DmaBufHeapManager::Block();
    curr_block_->global_fd = global_fd;
    curr_block_->size = mmap_size;
    curr_block_->ptr = nullptr;
    curr_block_->dmabuf_fd = -1;
    block_map_[global_fd] = curr_block_;

    if (!h->GetMappedBlock(curr_block_)) {
        LOG_ERROR_WITH_LOCATION() << "GetMappedBlock failed" << std::endl;
        delete curr_block_;
        curr_block_ = nullptr;
        return nullptr;
    }

    return curr_block_;
}

bool DalDbhReader::DeleteDbhBlockFromMap(int32_t global_fd)
{
    std::lock_guard<std::mutex> lkg(block_map_mutex_);

    if (block_map_.find(global_fd) != block_map_.end()) {
        auto curr_block_ = block_map_[global_fd];
        DmaBufHeapManager* h = DmaBufHeapManager::GetInstance();
        if (!h->DestroyBlock(curr_block_))
            return false;
        block_map_.erase(global_fd);
    }

    return true;
}
