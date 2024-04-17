#ifndef __DAL_FASTDDS_BUFFER_DESCRIPTOR_HPP__
#define __DAL_FASTDDS_BUFFER_DESCRIPTOR_HPP__

#include <atomic>
#include <cstdint>
#include <cstring>
#include <vector>
#include <mutex>
#include <condition_variable>
#include "dal_dmabufheap/dmabufheap.hpp"

namespace dal {

class BufferDescriptor {
public:
    BufferDescriptor()
    {
        msg_size_ = 0;
        ref_cnt_ = 0;
        memset(uuid_, 0, UUID_LEN);
    }

    ~BufferDescriptor() {}
public:
    const static uint32_t UUID_LEN = 8;

    DmaBufHeap::Block dbh_block_;
    uint32_t msg_size_;
    uint32_t ref_cnt_;
    uint8_t uuid_[UUID_LEN];
};

class BufferDescriptorRingBuffer {
public:
    explicit BufferDescriptorRingBuffer(size_t capacity) : capacity_(capacity), writer_p_(0), reader_p_(0)
    {
        buffer_.resize(capacity);
    }

    uint64_t GetWriteIndex() const {
        return writer_p_ % capacity_;
    }

    uint64_t GetReadIndex() const {
        return reader_p_ % capacity_;
    }

    // bool Push(const BufferDescriptor& item) {
    //     // std::unique_lock<std::mutex> lock(mutex_);
    //     // size_t next_writer_p = (writer_p_ + 1) % capacity_;
    //     // if (next_writer_p == reader_p_) {
    //     //     return false; // Buffer is full
    //     // }
    //     // buffer_[writer_p_] = item;
    //     // writer_p_ = next_writer_p;
    //     // lock.unlock();
    //     // condition_.notify_one();
    //     return true;
    // }

    // bool Pop(BufferDescriptor& item) {
    //     // std::unique_lock<std::mutex> lock(mutex_);
    //     // if (writer_p_ == reader_p_) {
    //     //     return false; // Buffer is empty
    //     // }
    //     // item = buffer_[reader_p_];
    //     // reader_p_ = (reader_p_ + 1) % capacity_;
    //     // lock.unlock();
    //     // condition_.notify_one();
    //     return true;
    // }

    bool Init(uint32_t block_size) {
        if (inited_.load()) {
            return true;
        }

        dal::DmaBufHeap* h = dal::DmaBufHeap::GetInstance();
        for (int i = 0; i < capacity_; i++) {
            if (!h->CreateBlock(block_size, &(buffer_[i].dbh_block_)))
                return false;
        }
        inited_.store(true);
        return true;
    }

public:
    std::vector<BufferDescriptor> buffer_;
    size_t capacity_;
    std::atomic<bool> inited_ = {false};
    uint32_t writer_p_;
    uint32_t reader_p_;
    std::mutex mutex_;
    std::condition_variable condition_;
};

} // dal
#endif /* __DAL_FASTDDS_BUFFER_DESCRIPTOR_HPP__ */
