#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>

#include "dal_dmabufheap/dmabufheap.hpp"
#include "dal_fastdds/dbh/DalDbhReliableWriter.hpp"

DalDbhReliableWriter::DalDbhReliableWriter() {}

DalDbhReliableWriter::~DalDbhReliableWriter() {}

bool DalDbhReliableWriter::WriteMsgToDbhBlock(void* msg)
{
    // create block when first write msg.
    if (is_first_write_.load()) {
        dal::DmaBufHeap* h = dal::DmaBufHeap::GetInstance();
        auto estimated_size = msg_ts_->getEstimatedSerializedSize(msg, msg_ts_callbacks_);
        auto block_size = GetDbhBlockSize(estimated_size);
        if (!h->CreateBlock(block_size, block_)) {
            std::cerr << "[DalDataWriterImpl::WriteMsgToDbhBlock] CreateBlock failed" << std::endl;
            return false;
        }

        dbh_send_notify_msg_.msg_size = estimated_size;
        is_first_write_.store(false);
    }

    // serialize msg to block without extra copy.
    eprosima::fastrtps::rtps::SerializedPayload_t payload;
    payload.max_size = block_->size;
    payload.data = reinterpret_cast<uint8_t*>(block_->ptr);
    eprosima::fastcdr::FastBuffer fastbuffer(reinterpret_cast<char*>(payload.data),
                                             payload.max_size);
    eprosima::fastcdr::Cdr ser(
        fastbuffer, eprosima::fastcdr::Cdr::DEFAULT_ENDIAN, eprosima::fastcdr::Cdr::DDS_CDR);
    if (msg_ts_->serializeROSmessage(msg, ser, msg_ts_callbacks_)) {
        payload.encapsulation =
            ser.endianness() == eprosima::fastcdr::Cdr::BIG_ENDIANNESS ? CDR_BE : CDR_LE;
        payload.length = (uint32_t)ser.getSerializedDataLength();

        std::cout << "serialize msg size: " << payload.length << std::endl;
    }

    payload.data = nullptr;  // avoid segment fault when SerializedPayload_t destructor is called.
    return true;
}

bool DalDbhReliableWriter::SendSendNotifyMsg()
{
    dbh_send_notify_msg_.global_fd = block_->global_fd;
    dbh_send_notify_msg_.mmap_size = block_->size;

    InstanceHandle_t f_handle;
    dal_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = static_cast<void*>(&dbh_send_notify_msg_);
    sdata.impl = dbh_send_notify_msg_ts_callbacks_;

    if (DAL_RETCODE_OK != dbh_send_notify_writer_->write(&sdata, f_handle)) {
        return false;
    }

    return true;
}

bool DalDbhReliableWriter::CreateDbhSendNotifyWriter()
{
    DataWriterQos f_qos;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;

    if (dbh_send_notify_writer_listener_) {
        writer_dbh_listener_ = new DataWriterListenerImplDbhExtend(
            dbh_send_notify_writer_listener_->GetCallbacks(), dbh_send_notify_writer_status_mask_);
    } else {
        dal_datawriter_listener_callbacks_t callbacks_;
        memset(&callbacks_, 0, sizeof(dal_datawriter_listener_callbacks_t));
        writer_dbh_listener_ =
            new DataWriterListenerImplDbhExtend(callbacks_, dbh_send_notify_writer_status_mask_);
    }

    // !TODO listener
    dbh_send_notify_writer_ = fastdds_pub_->create_datawriter(
        dbh_send_notify_topic_, f_qos, writer_dbh_listener_, dbh_send_notify_writer_status_mask_);
    if (dbh_send_notify_writer_) {
        return true;
    }
    return false;
}

bool DalDbhReliableWriter::CreateDbhRecvNotifyReader()
{
    dbh_recv_notify_subscriber_ = fastdds_participant_->create_subscriber(SUBSCRIBER_QOS_DEFAULT);

    DataReaderQos f_qos;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;

    // !TODO listener
    dbh_recv_notify_reader_ = dbh_recv_notify_subscriber_->create_datareader(
        dbh_recv_notify_topic_, f_qos, nullptr, StatusMask::all());
    if (dbh_recv_notify_reader_)
        return true;
    return false;
}

bool DalDbhReliableWriter::Write(void* msg)
{
    return WriteMsgToDbhBlock(msg) && SendSendNotifyMsg();
}
