#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <cstring>
#include <iostream>
#include <linux/dma-buf.h>
#include "libdmabufheap/dmabuf_heap.h"
#include "dal_dmabufheap/dmabufheap.hpp"

namespace dal {

DmaBufHeap* DmaBufHeap::instance_ = nullptr;

DmaBufHeap::DmaBufHeap()
{
    heap_fd_ = -1;
    std::cout << device_path_ << std::endl;
    if (0 != dmabuf_heap_open(const_cast<char*>(device_path_.c_str()), &heap_fd_)) {
        is_work_.store(false);
        return;
    }
    is_work_.store(true);
}

DmaBufHeap::~DmaBufHeap()
{
    if (is_work_.load()) {
        close(heap_fd_);
    }
}

DmaBufHeap* DmaBufHeap::GetInstance()
{
    if (nullptr == instance_) {
        instance_ = new DmaBufHeap();
    }
    return instance_;
}

bool DmaBufHeap::CreateBlock(uint32_t size, Block* block)
{
    if (!is_work_.load()) {
        return false;
    }

    if (nullptr == block) {
        std::cout << "[DmaBufHeap::CreateBlock] block is nullptr." << std::endl;
        return false;
    }

    if (0 != dmabuf_heap_alloc(heap_fd_, size, DMA_HEAP_VALID_HEAP_FLAGS, &block->dmabuf_fd)) {
        std::cout << "[DmaBufHeap::CreateBlock] dmabuf_heap_alloc failed." << std::endl;
        return false;
    }
    auto p =
        mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_POPULATE, block->dmabuf_fd, 0);
    if (p == MAP_FAILED) {
        std::cout << "[DmaBufHeap::CreateBlock] mmap failed." << std::endl;
        return false;
    }
    block->ptr = p;
    block->size = size;

    if (0 != dmabuf_heap_get_global_fd(heap_fd_, block->dmabuf_fd, &block->global_fd)) {
        std::cout << "[DmaBufHeap::CreateBlock] dmabuf_heap_get_global_fd failed." << std::endl;
        return false;
    }

    // std::cout << "[DmaBufHeap::CreateBlock] succeed, "
    //           << "  - dmabuf_fd: " << block->dmabuf_fd
    //           << "  - global_fd: " << block->global_fd
    //           << "  - size: " << block->size
    //           << "  - ptr: " << block->ptr
    //           << std::endl;

    return true;
}

bool DmaBufHeap::GetMappedBlock(Block* block)
{
    // std::cout << "[DmaBufHeap::GetMappedBlock] start" << std::endl;

    if (!is_work_.load()) {
        return false;
    }

    if (nullptr == block) {
        std::cout << "[DmaBufHeap::GetMappedBlock] block is nullptr." << std::endl;
        return false;
    }

    if (block->global_fd < 0) {
        std::cout << "[DmaBufHeap::GetMappedBlock] global_fd < 0." << std::endl;
        return false;
    }

    if (0 != dmabuf_heap_import_global_fd(
                 heap_fd_, block->global_fd, O_CLOEXEC | O_RDONLY, &block->dmabuf_fd)) {
        std::cout << "[DmaBufHeap::GetMappedBlock] dmabuf_heap_import_global_fd failed."
                  << std::endl;
        return false;
    }

    auto p = mmap(NULL, block->size, PROT_READ, MAP_SHARED | MAP_POPULATE, block->dmabuf_fd, 0);
    if (p == MAP_FAILED) {
        std::cout << "[DmaBufHeap::GetMappedBlock] mmap failed." << std::endl;
        return false;
    }

    block->ptr = p;


    // std::cout << "[DmaBufHeap::GetMappedBlock] succeed, "
    //     << "  - dmabuf_fd: " << block->dmabuf_fd
    //     << "  - global_fd: " << block->global_fd
    //     << "  - size: " << block->size
    //     << "  - ptr: " << block->ptr
    //     << std::endl;
    return true;
}

bool DmaBufHeap::DestroyBlock(Block* block)
{
    if (!is_work_.load()) {
        return false;
    }

    if (nullptr == block) {
        std::cout << "[DmaBufHeap::DestroyBlock] block is nullptr." << std::endl;
        return false;
    }

    if (block->ptr != MAP_FAILED) {
        munmap(block->ptr, block->size);
    }

    if (block->dmabuf_fd >= 0) {
        close(block->dmabuf_fd);
    }

    // std::cout << "[DmaBufHeap::DestroyBlock] succeed, "
    //           << "  - dmabuf_fd: " << block->dmabuf_fd
    //           << "  - global_fd: " << block->global_fd
    //           << "  - size: " << block->size
    //           << "  - ptr: " << block->ptr
    //           << std::endl;
    return true;
}

bool DmaBufHeap::ResizeBlock(uint32_t size, Block* block)
{
    return DestroyBlock(block) && CreateBlock(size, block);
}

bool DmaBufHeap::WriteAndSyncBlock(Block* block, uint32_t pos, void* data, uint32_t size)
{
    if (!is_work_.load()) {
        return false;
    }

    if (nullptr == block) {
        std::cout << "[DmaBufHeap::WriteAndSyncBlock] block is nullptr." << std::endl;
        return false;
    }

    if (block->dmabuf_fd < 0) {
        std::cout << "[DmaBufHeap::WriteAndSyncBlock] dmabuf_fd < 0." << std::endl;
        return false;
    }

    if (pos + size > block->size) {
        std::cout << "[DmaBufHeap::WriteAndSyncBlock] pos + size > block->size." << std::endl;
        return false;
    }

    if (block->ptr == MAP_FAILED) {
        std::cout << "[DmaBufHeap::WriteAndSyncBlock] block->ptr == MAP_FAILED." << std::endl;
        return false;
    }

    memcpy(reinterpret_cast<char*>(block->ptr) + pos, data, size);
    dmabuf_heap_sync_cache_clean(reinterpret_cast<char*>(block->ptr),
                                 reinterpret_cast<char*>(block->ptr) + block->size);

    return true;
}

bool DmaBufHeap::SyncAndReadBlock(Block* block, uint32_t pos, void* data, uint32_t size)
{
    if (!is_work_.load()) {
        return false;
    }

    // std::cout << "[DmaBufHeap::SyncAndReadBlock] start, "
    //     << "  - dmabuf_fd: " << block->dmabuf_fd
    //     << "  - global_fd: " << block->global_fd
    //     << "  - size: " << block->size
    //     << "  - ptr: " << block->ptr
    //     << "  - data : " << data
    //     << "  - pos : " << pos
    //     << "  - size : " << size
    //     << std::endl;

    if (nullptr == block) {
        std::cout << "[DmaBufHeap::SyncAndReadBlock] block is nullptr." << std::endl;
        return false;
    }

    if (block->dmabuf_fd < 0) {
        std::cout << "[DmaBufHeap::SyncAndReadBlock] dmabuf_fd < 0." << std::endl;
        return false;
    }

    if (pos + size > block->size) {
        std::cout << "[DmaBufHeap::SyncAndReadBlock] pos + size > block->size." << std::endl;
        return false;
    }

    if (block->ptr == MAP_FAILED) {
        std::cout << "[DmaBufHeap::SyncAndReadBlock] block->ptr == MAP_FAILED." << std::endl;
        return false;
    }

    dmabuf_heap_sync_cache_inval(reinterpret_cast<char*>(block->ptr),
                                 reinterpret_cast<char*>(block->ptr) + block->size);
    memcpy(data, reinterpret_cast<char*>(block->ptr) + pos, size);

    // std::cout << "[DmaBufHeap::SyncAndReadBlock] end, "
    // << "  - dmabuf_fd: " << block->dmabuf_fd
    // << "  - global_fd: " << block->global_fd
    // << "  - size: " << block->size
    // << "  - ptr: " << block->ptr
    // << "  - data : " << data
    // << "  - pos : " << pos
    // << "  - size : " << size
    // << std::endl;

    return true;
}

bool DmaBufHeap::SyncBlockReadMode(Block* block)
{
    // std::cout << "[DmaBufHeap::SyncBlockReadMode] start, "
    // << "  - dmabuf_fd: " << block->dmabuf_fd
    // << "  - global_fd: " << block->global_fd
    // << "  - size: " << block->size
    // << "  - ptr: " << block->ptr
    // << std::endl;

    if (!is_work_.load()) {
        return false;
    }

    if (nullptr == block) {
        std::cout << "[DmaBufHeap::SyncAndReadBlock] block is nullptr." << std::endl;
        return false;
    }

    if (block->dmabuf_fd < 0) {
        std::cout << "[DmaBufHeap::SyncAndReadBlock] dmabuf_fd < 0." << std::endl;
        return false;
    }

    if (block->ptr == MAP_FAILED) {
        std::cout << "[DmaBufHeap::SyncAndReadBlock] block->ptr == MAP_FAILED." << std::endl;
        return false;
    }

    std::cout << "[DmaBufHeap::SyncBlockReadMode] 111 " << std::endl;
    dmabuf_heap_sync_cache_inval(reinterpret_cast<char*>(block->ptr),
                                 reinterpret_cast<char*>(block->ptr) + block->size);

    // std::cout << "[DmaBufHeap::SyncBlockReadMode] end, "
    // << "  - dmabuf_fd: " << block->dmabuf_fd
    // << "  - global_fd: " << block->global_fd
    // << "  - size: " << block->size
    // << "  - ptr: " << block->ptr
    // << std::endl;

    return true;
}
}  // namespace dal