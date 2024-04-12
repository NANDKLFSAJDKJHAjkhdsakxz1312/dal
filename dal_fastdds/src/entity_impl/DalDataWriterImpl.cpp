/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <unistd.h>
#include "dal_fastdds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_builtin/msg/dal_dma_buf_heap_send_notify_msg.hpp"
#include <fastdds/dds/subscriber/Subscriber.hpp>

DalDataWriterImpl::DalDataWriterImpl(DataWriter* fastdds_datawriter,
                                     DataWriterListenerImpl* listener)
{
    fastdds_datawriter_ = fastdds_datawriter;
    listener_ = listener;

    char* env_value = std::getenv("DAL_DMABUFHEAP_TEST");
    if (env_value != nullptr && std::atoi(env_value) == 1) {
        is_dbh_.store(true);

        dal::DmaBufHeap* h = dal::DmaBufHeap::GetInstance();
        block_ = new dal::DmaBufHeap::Block();

        dbh_send_notify_msg_.global_fd = -1;
        dbh_send_notify_msg_.offset = 0;
        dbh_send_notify_msg_.mmap_size = 0;
        dbh_send_notify_msg_.msg_size = 0;
        dbh_send_notify_msg_.index = 0;
        for (auto& ch : dbh_send_notify_msg_.uuid) {
            ch = 0;
        }
    }
}

DalDataWriterImpl::~DalDataWriterImpl()
{
    if (is_dbh_.load()) {
        // fastdds_pub_->delete_datawriter(dbh_send_notify_writer_);
        dbh_recv_notify_subscriber_->delete_datareader(dbh_recv_notify_reader_);
        fastdds_participant_->delete_subscriber(dbh_recv_notify_subscriber_);
        fastdds_participant_->delete_topic(dbh_send_notify_topic_);
        fastdds_participant_->delete_topic(dbh_recv_notify_topic_);
    }
}

DataWriter*& DalDataWriterImpl::FastddsDataWriter()
{
    return fastdds_datawriter_;
}

DomainParticipant*& DalDataWriterImpl::FastddsDomainParticipant()
{
    return fastdds_participant_;
}

void DalDataWriterImpl::SetFastddsDomainParticipant(DomainParticipant*& participant)
{
    fastdds_participant_ = participant;
}

Publisher*& DalDataWriterImpl::FastddsPublisher()
{
    return fastdds_pub_;
}

void DalDataWriterImpl::SetFastddsPublisher(Publisher*& publisher)
{
    fastdds_pub_ = publisher;
}

bool DalDataWriterImpl::CreateDbhBuiltinEntities(const std::string& topic_name)
{
    if (!is_dbh_.load())
        return false;

    return CreateDbhTopic(topic_name) && CreateDbhSendNotifyWriter() && CreateDbhRecvNotifyReader();
}

extern "C" {
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapSendNotifyMsg();
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg();
}

void DalDataWriterImpl::SetDbhSendNotifyWriterListener(DataWriterListenerImpl* listener)
{
    dbh_send_notify_writer_listener_ = listener;
}

void DalDataWriterImpl::SetDbhSendNotifyWriterQos(DataWriterQos* qos)
{
    dbh_send_notify_writer_qos_ = qos;
}

void DalDataWriterImpl::SetDbhSendNotifyWriterStatusMask(const StatusMask& mask)
{
    dbh_send_notify_writer_status_mask_ = mask;
}

void DalDataWriterImpl::SetTypeSupport(const void* ts)
{
    if (!ts)
        return;
    msg_ts_callbacks_ = static_cast<const message_type_support_callbacks_t*>(ts);
    if (!msg_ts_) {
        msg_ts_ = new (std::nothrow) MessageTypeSupport_cpp(msg_ts_callbacks_);
    }
}

bool DalDataWriterImpl::CreateDbhTopic(const std::string& topic_name)
{
    // !TODO more complex, use hash
    dbh_send_notify_topic_name_ = topic_name + "_dbh_send_notify";
    dbh_recv_notify_topic_name_ = topic_name + "_dbh_recv_notify";

    auto participant = FastddsDomainParticipant();

    // We don't load lib but call func directly.
    const dalidl_message_type_support_t* send_notify_ts_handle =
        dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapSendNotifyMsg();
    dbh_send_notify_msg_ts_callbacks_ =
        static_cast<const message_type_support_callbacks_t*>(send_notify_ts_handle->data);
    std::string send_notify_type_name = _create_type_name(dbh_send_notify_msg_ts_callbacks_);
    auto send_notify_tsupport = new (std::nothrow) MessageTypeSupport_cpp(dbh_send_notify_msg_ts_callbacks_);
    auto send_notify_ts = new TypeSupport(send_notify_tsupport);
    send_notify_ts->register_type(participant);
    dbh_send_notify_topic_ = participant->create_topic(
        dbh_send_notify_topic_name_, send_notify_type_name, TOPIC_QOS_DEFAULT);
    if (!dbh_send_notify_topic_)
        return false;

    // We don't load lib but call func directly.
    const dalidl_message_type_support_t* recv_notify_ts_handle =
        dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg();
    auto recv_notify_callbacks =
        static_cast<const message_type_support_callbacks_t*>(recv_notify_ts_handle->data);
    std::string recv_notify_type_name = _create_type_name(recv_notify_callbacks);
    auto recv_notify_tsupport = new (std::nothrow) MessageTypeSupport_cpp(recv_notify_callbacks);
    auto recv_notify_ts = new TypeSupport(recv_notify_tsupport);
    recv_notify_ts->register_type(participant);
    dbh_recv_notify_topic_ = participant->create_topic(
        dbh_recv_notify_topic_name_, recv_notify_type_name, TOPIC_QOS_DEFAULT);
    if (!dbh_recv_notify_topic_)
        return false;

    return true;
}

bool DalDataWriterImpl::CreateDbhSendNotifyWriter()
{
    auto publisher = FastddsPublisher();

    DataWriterQos f_qos;
    f_qos.durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;

    // !TODO listener
    dbh_send_notify_writer_ = publisher->create_datawriter(dbh_send_notify_topic_,
                                                           f_qos,
                                                           dbh_send_notify_writer_listener_,
                                                           dbh_send_notify_writer_status_mask_);
    if (dbh_send_notify_writer_) {
        fastdds_datawriter_ = dbh_send_notify_writer_;
        return true;
    }
    return false;
}

bool DalDataWriterImpl::CreateDbhRecvNotifyReader()
{
    auto participant = FastddsDomainParticipant();
    dbh_recv_notify_subscriber_ = participant->create_subscriber(SUBSCRIBER_QOS_DEFAULT);

    DataReaderQos f_qos;
    f_qos.durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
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

DataWriter* DalDataWriterImpl::GetDbhSendNotifyWriter()
{
    return dbh_send_notify_writer_;
}

uint32_t DalDataWriterImpl::GetDbhBlockSize(uint32_t msg_size)
{
    long page_size = sysconf(_SC_PAGE_SIZE);
    if (page_size == -1) {
        return 0;
    }

    uint32_t num_pages = (msg_size + page_size - 1) / page_size;
    return num_pages * page_size;
}

bool DalDataWriterImpl::WriteMsgToDbhBlock(void* msg)
{
    if (!is_dbh_.load())
        return false;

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

    payload.data = nullptr; // avoid segment fault when SerializedPayload_t destructor is called.
    return true;
}

bool DalDataWriterImpl::SendSendNotifyMsg()
{
    if (!is_dbh_.load())
        return false;

    dbh_send_notify_msg_.global_fd = block_->global_fd;
    dbh_send_notify_msg_.mmap_size = block_->size;

    InstanceHandle_t f_handle;
    dal_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = static_cast<void*>(&dbh_send_notify_msg_);
    sdata.impl = dbh_send_notify_msg_ts_callbacks_;

    if (DAL_RETCODE_OK != dbh_send_notify_writer_->write(&sdata, f_handle))
    {
        return false;
    }

    return true;
}