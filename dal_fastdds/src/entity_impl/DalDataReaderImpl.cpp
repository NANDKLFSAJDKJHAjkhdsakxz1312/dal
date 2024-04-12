/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/entity_impl/DalDataReaderImpl.hpp"
#include "dal_fastrtps_cpp/type_support_common.hpp"
#include <fastdds/dds/publisher/Publisher.hpp>
#include "fastdds/dds/core/StackAllocatedSequence.hpp"

DalDataReaderImpl::DalDataReaderImpl(DataReader* fastdds_datareader,
                                     DataReaderListenerImpl* listener)
{
    fastdds_datareader_ = fastdds_datareader;
    listener_ = listener;

    char* env_value = std::getenv("DAL_DMABUFHEAP_TEST");
    if (env_value != nullptr && std::atoi(env_value) == 1) {
        is_dbh_.store(true);

        dal::DmaBufHeap* h = dal::DmaBufHeap::GetInstance();
        block_ = new dal::DmaBufHeap::Block();
    }
}

DalDataReaderImpl::~DalDataReaderImpl()
{
    if (is_dbh_.load()) {
        // fastdds_sub_->delete_datareader(dbh_send_notify_reader_);
        dbh_recv_notify_publisher_->delete_datawriter(dbh_recv_notify_writer_);
        fastdds_participant_->delete_publisher(dbh_recv_notify_publisher_);
        fastdds_participant_->delete_topic(dbh_send_notify_topic_);
        fastdds_participant_->delete_topic(dbh_recv_notify_topic_);
    }
}

DataReader*& DalDataReaderImpl::FastddsDataReader()
{
    return fastdds_datareader_;
}

DomainParticipant*& DalDataReaderImpl::FastddsDomainParticipant()
{
    return fastdds_participant_;
}

void DalDataReaderImpl::SetFastddsDomainParticipant(DomainParticipant*& participant)
{
    fastdds_participant_ = participant;
}

Subscriber*& DalDataReaderImpl::FastddsSubscriber()
{
    return fastdds_sub_;
}

void DalDataReaderImpl::SetFastddsSubscriber(Subscriber*& subscriber)
{
    fastdds_sub_ = subscriber;
}

bool DalDataReaderImpl::CreateDbhBuiltinEntities(const std::string& topic_name)
{
    if (!is_dbh_.load())
        return false;

    return CreateDbhTopic(topic_name) && CreateDbhSendNotifyReader() && CreateDbhRecvNotifyWriter();
}

extern "C" {
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapSendNotifyMsg();
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg();
}

void DalDataReaderImpl::SetDbhSendNotifyReaderListener(DataReaderListenerImpl* listener)
{
    dbh_send_notify_reader_listener_ = listener;
}

void DalDataReaderImpl::SetDbhSendNotifyReaderQos(DataReaderQos* qos)
{
    dbh_send_notify_reader_qos_ = qos;
}

void DalDataReaderImpl::SetDbhSendNotifyReaderStatusMask(const StatusMask& mask)
{
    dbh_send_notify_reader_status_mask_ = mask;
}

void DalDataReaderImpl::SetTypeSupport(const void* ts)
{
    if (!ts)
        return;
    msg_ts_callbacks_ = static_cast<const message_type_support_callbacks_t*>(ts);
    if (!msg_ts_) {
        msg_ts_ = new (std::nothrow) MessageTypeSupport_cpp(msg_ts_callbacks_);
    }
}

bool DalDataReaderImpl::CreateDbhTopic(const std::string& topic_name)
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
    auto send_notify_tsupport =
        new (std::nothrow) MessageTypeSupport_cpp(dbh_send_notify_msg_ts_callbacks_);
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

bool DalDataReaderImpl::CreateDbhRecvNotifyWriter()
{
    auto participant = FastddsDomainParticipant();
    dbh_recv_notify_publisher_ = participant->create_publisher(PUBLISHER_QOS_DEFAULT);

    DataWriterQos f_qos;
    f_qos.durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;

    // !TODO listener
    dbh_recv_notify_writer_ = dbh_recv_notify_publisher_->create_datawriter(
        dbh_recv_notify_topic_, f_qos, nullptr, StatusMask::all());
    if (dbh_recv_notify_writer_)
        return true;
    return false;
}

bool DalDataReaderImpl::CreateDbhSendNotifyReader()
{
    auto subscriber = FastddsSubscriber();

    DataReaderQos f_qos;
    f_qos.durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;

    // !TODO listener
    dbh_send_notify_reader_ = subscriber->create_datareader(dbh_send_notify_topic_,
                                                            f_qos,
                                                            dbh_send_notify_reader_listener_,
                                                            dbh_send_notify_reader_status_mask_);
    if (dbh_send_notify_reader_) {
        fastdds_datareader_ = dbh_send_notify_reader_;
        return true;
    }
    return false;
}

DataReader* DalDataReaderImpl::GetDbhSendNotifyReader()
{
    return dbh_send_notify_reader_;
}

bool DalDataReaderImpl::RecvDbhSendNotifyMsg(eprosima::fastdds::dds::SampleInfoSeq& info_seq)
{
    dal_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = &dbh_send_notify_msg_;
    sdata.impl = dbh_send_notify_msg_ts_callbacks_;
    eprosima::fastdds::dds::StackAllocatedSequence<void*, 1> data_values;
    const_cast<void**>(data_values.buffer())[0] = &sdata;
    if (ReturnCode_t::RETCODE_OK != dbh_send_notify_reader_->take(data_values, info_seq, 1)) {
        return false;
    }

    // for debug
    // std::cout << "[RecvDbhSendNotifyMsg] global_fd = " << dbh_send_notify_msg_.global_fd
    //           << ", mmap_size = " << dbh_send_notify_msg_.mmap_size 
    //           << ", msg_size = " << dbh_send_notify_msg_.msg_size 
    //           << ", index = " << dbh_send_notify_msg_.index
    //           << std::endl;

    return true;
}

void DalDataReaderImpl::ParseDbhSendNotifyMsg()
{
    dbh_send_notify_global_fd = dbh_send_notify_msg_.global_fd;
    dbh_send_notify_offset = dbh_send_notify_msg_.offset;
    dbh_send_notify_mmap_size = dbh_send_notify_msg_.mmap_size;
    dbh_send_notify_msg_size = dbh_send_notify_msg_.msg_size;
    dbh_send_notify_index = dbh_send_notify_msg_.index;
    for (int i = 0; i < 8; i++) {
        dbh_send_notify_uuid[i] = dbh_send_notify_msg_.uuid[i];
    }
}

bool DalDataReaderImpl::GetMsgFromDbhBlock(void* msg)
{
    if (!is_dbh_.load())
        return false;

    if (dbh_send_notify_global_fd == -1)
        return false;

    bool ret;

    block_->global_fd = dbh_send_notify_global_fd;
    block_->size = dbh_send_notify_mmap_size;
    dal::DmaBufHeap* h = dal::DmaBufHeap::GetInstance();
    ret = h->GetMappedBlock(block_);
    if (!ret) {
        std::cout << "[DalDataReaderImpl::GetMsgFromDbhBlock] GetMappedBlock failed" << std::endl;
        return false;
    }

    ret = h->SyncBlockReadMode(block_);
    if (!ret) {
        std::cout << "[DalDataReaderImpl::GetMsgFromDbhBlock] SyncBlockReadMode failed"
                  << std::endl;
        return false;
    }

    eprosima::fastcdr::FastBuffer fastbuffer((char*)block_->ptr, dbh_send_notify_msg_size);
    eprosima::fastcdr::Cdr deser(
        fastbuffer, eprosima::fastcdr::Cdr::DEFAULT_ENDIAN, eprosima::fastcdr::Cdr::DDS_CDR);
    if (!msg_ts_->deserializeROSmessage(deser, msg, msg_ts_callbacks_)) {
        return false;
    }

    return true;
}