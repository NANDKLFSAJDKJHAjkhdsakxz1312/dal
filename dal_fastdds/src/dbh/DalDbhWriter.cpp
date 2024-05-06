#include <unistd.h>
#include "dal_fastdds/dbh/DalDbhWriter.hpp"

DalDbhWriter::DalDbhWriter()
{
    dbh_send_notify_msg_.global_fd = -1;
    dbh_send_notify_msg_.offset = 0;
    dbh_send_notify_msg_.mmap_size = 0;
    dbh_send_notify_msg_.msg_size = 0;
    dbh_send_notify_msg_.index = 0;
    for (auto& ch : dbh_send_notify_msg_.uuid) {
        ch = 0;
    }

    const char* env_var_value = std::getenv("DAL_DBH_DEBUG");
    if (env_var_value != nullptr && std::atoi(env_var_value) == 1) {
        is_debug_print_enabled_ = true;
    }
}

DalDbhWriter::~DalDbhWriter()
{
    fastdds_pub_->delete_datawriter(dbh_send_notify_writer_);
    if (dbh_recv_notify_reader_)
        dbh_recv_notify_subscriber_->delete_datareader(dbh_recv_notify_reader_);
    if (dbh_recv_notify_subscriber_)
        fastdds_participant_->delete_subscriber(dbh_recv_notify_subscriber_);
    fastdds_participant_->delete_topic(dbh_send_notify_topic_);
    fastdds_participant_->delete_topic(dbh_recv_notify_topic_);

    fastdds_pub_->delete_datawriter(dbh_info_writer_);
    fastdds_participant_->delete_topic(dbh_info_topic_);
}

void DalDbhWriter::SetFastddsPublisher(Publisher*& publisher)
{
    fastdds_pub_ = publisher;
}

void DalDbhWriter::SetFastddsDomainParticipant(DomainParticipant*& participant)
{
    fastdds_participant_ = participant;
}

void DalDbhWriter::SetDbhSendNotifyWriterListener(DataWriterListenerImpl* listener)
{
    dbh_send_notify_writer_listener_ = listener;
}

void DalDbhWriter::SetDbhSendNotifyWriterQos(const DataWriterQos& qos)
{
    dbh_send_notify_writer_qos_ = qos;
}

void DalDbhWriter::SetDbhSendNotifyWriterStatusMask(const StatusMask& mask)
{
    dbh_send_notify_writer_status_mask_ = mask;
}

void DalDbhWriter::SetTypeSupport(const void* ts)
{
    if (!ts)
        return;
    msg_ts_callbacks_ = static_cast<const message_type_support_callbacks_t*>(ts);
    if (!msg_ts_) {
        msg_ts_ = new (std::nothrow) MessageTypeSupport_cpp(msg_ts_callbacks_);
    }
}

void DalDbhWriter::SetOriginTopicName(const std::string& origin_topic_name)
{
    origin_topic_name_ = origin_topic_name;
}

DataWriter* DalDbhWriter::GetDbhSendNotifyWriter()
{
    return dbh_send_notify_writer_;
}

bool DalDbhWriter::CreateDbhBuiltinEntities()
{
    return CreateDbhTopic() && CreateDbhSendNotifyWriter() && CreateDbhRecvNotifyReader() &&
           CreateDbhInfoWriter();
}

extern "C" {
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapSendNotifyMsg();
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg();
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapInfo();
}

bool DalDbhWriter::CreateDbhTopic()
{
    if (origin_topic_name_.length() == 0 || origin_topic_name_ == "") {
        std::cerr << "origin topic name is empty" << std::endl;
        return false;
    }
    // !TODO more complex, use hash
    dbh_send_notify_topic_name_ = origin_topic_name_ + "_dbh_send_notify";
    dbh_recv_notify_topic_name_ = origin_topic_name_ + "_dbh_recv_notify";
    dbh_info_topic_name_ = origin_topic_name_ + "_dbh_info";

    if (!fastdds_participant_) {
        return false;
    }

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
    dbh_recv_notify_msg_ts_callbacks_ =
        static_cast<const message_type_support_callbacks_t*>(recv_notify_ts_handle->data);
    std::string recv_notify_type_name = _create_type_name(dbh_recv_notify_msg_ts_callbacks_);
    auto recv_notify_tsupport =
        new (std::nothrow) MessageTypeSupport_cpp(dbh_recv_notify_msg_ts_callbacks_);
    auto recv_notify_ts = new TypeSupport(recv_notify_tsupport);
    recv_notify_ts->register_type(fastdds_participant_);
    dbh_recv_notify_topic_ = fastdds_participant_->create_topic(
        dbh_recv_notify_topic_name_, recv_notify_type_name, TOPIC_QOS_DEFAULT);
    if (!dbh_recv_notify_topic_)
        return false;

    // We don't load lib but call func directly.
    const dalidl_message_type_support_t* info_ts_handle =
        dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapInfo();
    dbh_info_ts_callbacks_ =
        static_cast<const message_type_support_callbacks_t*>(info_ts_handle->data);
    std::string dbh_info_type_name = _create_type_name(dbh_info_ts_callbacks_);
    auto dbh_info_tsupport = new (std::nothrow) MessageTypeSupport_cpp(dbh_info_ts_callbacks_);
    auto dbh_info_ts = new TypeSupport(dbh_info_tsupport);
    dbh_info_ts->register_type(fastdds_participant_);
    dbh_info_topic_ = fastdds_participant_->create_topic(
        dbh_info_topic_name_, dbh_info_type_name, TOPIC_QOS_DEFAULT);
    if (!dbh_info_topic_)
        return false;

    return true;
}

bool DalDbhWriter::CreateDbhInfoWriter()
{
    DataWriterQos f_qos;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;
    f_qos.durability().kind = VOLATILE_DURABILITY_QOS;

#ifdef DAL_FASTDDS_DATA_SHARING_DISABLED
    f_qos.data_sharing().off();
#endif

    // !TODO listener
    dbh_info_writer_ =
        fastdds_pub_->create_datawriter(dbh_info_topic_, f_qos, nullptr, StatusMask::none());
    if (dbh_info_writer_) {
        return true;
    }
    return false;
}

uint32_t DalDbhWriter::GetDbhBlockSize(uint32_t msg_size)
{
    long page_size = sysconf(_SC_PAGE_SIZE);
    if (page_size == -1) {
        return 0;
    }

    uint32_t num_pages = (msg_size + page_size - 1) / page_size;
    return num_pages * page_size;
}