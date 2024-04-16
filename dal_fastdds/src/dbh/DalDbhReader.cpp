// #include <unistd.h>
#include "dal_fastdds/dbh/DalDbhReader.hpp"
#include "fastdds/dds/core/StackAllocatedSequence.hpp"
#include <fastdds/dds/subscriber/DataReader.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>

DalDbhReader::DalDbhReader()
{
    block_ = new dal::DmaBufHeap::Block();
}

DalDbhReader::~DalDbhReader()
{
    // fastdds_sub_->delete_datareader(dbh_send_notify_reader_);
    dbh_recv_notify_publisher_->delete_datawriter(dbh_recv_notify_writer_);
    fastdds_participant_->delete_publisher(dbh_recv_notify_publisher_);
    fastdds_participant_->delete_topic(dbh_send_notify_topic_);
    fastdds_participant_->delete_topic(dbh_recv_notify_topic_);
}

void DalDbhReader::SetFastddsSubscriber(Subscriber*& subscriber)
{
    fastdds_sub_ = subscriber;
}

void DalDbhReader::SetFastddsDomainParticipant(DomainParticipant*& participant)
{
    fastdds_participant_ = participant;
}

bool DalDbhReader::CreateDbhBuiltinEntities()
{
    return CreateDbhTopic() && CreateDbhSendNotifyReader() && CreateDbhRecvNotifyWriter();
}

extern "C" {
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapSendNotifyMsg();
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg();
}

void DalDbhReader::SetDbhSendNotifyReaderListener(DataReaderListenerImpl* listener)
{
    dbh_send_notify_reader_listener_ = listener;
}

void DalDbhReader::SetDbhSendNotifyReaderQos(DataReaderQos* qos)
{
    dbh_send_notify_reader_qos_ = qos;
}

void DalDbhReader::SetDbhSendNotifyReaderStatusMask(const StatusMask& mask)
{
    dbh_send_notify_reader_status_mask_ = mask;
}

void DalDbhReader::SetTypeSupport(const void* ts)
{
    if (!ts)
        return;
    msg_ts_callbacks_ = static_cast<const message_type_support_callbacks_t*>(ts);
    if (!msg_ts_) {
        msg_ts_ = new (std::nothrow) MessageTypeSupport_cpp(msg_ts_callbacks_);
    }
}

void DalDbhReader::SetOriginTopicName(const std::string& origin_topic_name)
{
    origin_topic_name_ = origin_topic_name;
}

bool DalDbhReader::CreateDbhTopic()
{
    if (origin_topic_name_.length() == 0 || origin_topic_name_ == "") {
        std::cerr << "origin topic name is empty" << std::endl;
        return false;
    }

    // !TODO more complex, use hash
    dbh_send_notify_topic_name_ = origin_topic_name_ + "_dbh_send_notify";
    dbh_recv_notify_topic_name_ = origin_topic_name_ + "_dbh_recv_notify";

    // We don't load lib but call func directly.
    const dalidl_message_type_support_t* send_notify_ts_handle =
        dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapSendNotifyMsg();
    dbh_send_notify_msg_ts_callbacks_ =
        static_cast<const message_type_support_callbacks_t*>(send_notify_ts_handle->data);
    std::string send_notify_type_name = _create_type_name(dbh_send_notify_msg_ts_callbacks_);
    auto send_notify_tsupport =
        new (std::nothrow) MessageTypeSupport_cpp(dbh_send_notify_msg_ts_callbacks_);
    auto send_notify_ts = new TypeSupport(send_notify_tsupport);
    send_notify_ts->register_type(fastdds_participant_);
    dbh_send_notify_topic_ = fastdds_participant_->create_topic(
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
    recv_notify_ts->register_type(fastdds_participant_);
    dbh_recv_notify_topic_ = fastdds_participant_->create_topic(
        dbh_recv_notify_topic_name_, recv_notify_type_name, TOPIC_QOS_DEFAULT);
    if (!dbh_recv_notify_topic_)
        return false;

    return true;
}

bool DalDbhReader::CreateDbhRecvNotifyWriter()
{
    DataWriterQos f_qos;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;

    dbh_recv_notify_publisher_ = fastdds_participant_->create_publisher(PUBLISHER_QOS_DEFAULT);
    dbh_recv_notify_writer_ = dbh_recv_notify_publisher_->create_datawriter(
        dbh_recv_notify_topic_, f_qos, nullptr, StatusMask::all());
    if (dbh_recv_notify_writer_)
        return true;
    return false;
}

bool DalDbhReader::CreateDbhSendNotifyReader()
{
    DataReaderQos f_qos;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;

    dbh_send_notify_reader_ = fastdds_sub_->create_datareader(dbh_send_notify_topic_,
                                                              f_qos,
                                                              dbh_send_notify_reader_listener_,
                                                              dbh_send_notify_reader_status_mask_);
    if (dbh_send_notify_reader_) {
        return true;
    }
    return false;
}

DataReader* DalDbhReader::GetDbhSendNotifyReader()
{
    return dbh_send_notify_reader_;
}

bool DalDbhReader::RecvDbhSendNotifyMsg(eprosima::fastdds::dds::SampleInfoSeq& info_seq)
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

void DalDbhReader::ParseDbhSendNotifyMsg()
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

bool DalDbhReader::GetMsgFromDbhBlock(void* msg)
{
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