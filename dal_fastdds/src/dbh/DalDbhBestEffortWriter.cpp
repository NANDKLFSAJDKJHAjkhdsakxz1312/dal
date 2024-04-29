#include "dal_fastdds/dbh/DalDbhBestEffortWriter.hpp"

#include "dal_dmabufheap/DmaBufHeapManager.hpp"
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>
#include "md5.hpp"

DalDbhBestEffortWriter::DalDbhBestEffortWriter() {}

DalDbhBestEffortWriter::~DalDbhBestEffortWriter()
{
    if (ringbuffer_)
        delete ringbuffer_;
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
    uint32_t estimated_size = 0;
    if (is_first_write_.load()) {
        dal_dmabufheap::DmaBufHeapManager* h = dal_dmabufheap::DmaBufHeapManager::GetInstance();
        estimated_size = msg_ts_->getEstimatedSerializedSize(msg, msg_ts_callbacks_);
        auto block_size = GetDbhBlockSize(estimated_size);
        if (!ringbuffer_) {
            ringbuffer_ = new dal_dmabufheap::BufferDescriptorRingBuffer(RINGBUFFER_LEN);
        }
        if (!ringbuffer_->Init(block_size)) {
            std::cerr << "[DalDbhReliableWriter::Write] ringbuffer init failed" << std::endl;
            return false;
        }
        is_first_write_.store(false);
    }

    {
        std::lock_guard<std::mutex> lock(ringbuffer_->ringbuffer_mutex_);

        auto& buffer_desc_ = ringbuffer_->buffer_[ringbuffer_->GetWriteIndex()];
        auto& block_tmp_ = ringbuffer_->buffer_[ringbuffer_->GetWriteIndex()].dbh_block_;

        // resize block if msg size is larger than block size.
        dal_dmabufheap::DmaBufHeapManager* h = dal_dmabufheap::DmaBufHeapManager::GetInstance();
        estimated_size = msg_ts_->getEstimatedSerializedSize(msg, msg_ts_callbacks_);
        if (estimated_size > block_tmp_.size) {
            auto block_size = GetDbhBlockSize(estimated_size);
            if (!h->ResizeBlock(block_size, &block_tmp_)) {
                std::cerr << "[DalDbhReliableWriter::Write] resize block failed" << std::endl;
                return false;
            }
        }

        // serialize msg to block with extra copy.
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
            using namespace websocketpp::md5;
            char digest[16];
            md5_state_t state;
            size_t md5_calc_size = estimated_size >= 10000 ? 10000 : estimated_size;
            md5_init(&state);
            md5_append(&state, (md5_byte_t const *)payload.data, md5_calc_size);
            md5_finish(&state, (md5_byte_t *)digest);

            std::cout << "[send notify writer ------>]"
                      << ", md5sum = ";
            for (int i = 0; i < 16; i++) {
                std::cout << std::hex << (int)digest[i];
            }
            std::cout << std::endl;
        }

        // sync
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
            std::cout << "[send notify writer ------>]"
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
