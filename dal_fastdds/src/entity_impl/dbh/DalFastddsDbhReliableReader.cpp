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

#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>
#include "fastdds/dds/core/StackAllocatedSequence.hpp"

#include "dal_utils/MD5Helper.hpp"
#include "dal_fastdds/utils/log.hpp"
#include "dal_fastdds/entity_impl/dbh/DalFastddsDbhReliableReader.hpp"
#include "dal_fastdds/listener_impl/dbh/DbhInfoReaderListener.hpp"

DalFastddsDbhReliableReader::DalFastddsDbhReliableReader() {}

DalFastddsDbhReliableReader::~DalFastddsDbhReliableReader()
{
    if (!is_builtin_entities_created_.load())
        return;

    DomainParticipant* participant = reinterpret_cast<DomainParticipant*>(dds_participant_);
    Publisher* pub = reinterpret_cast<Publisher*>(dds_dbh_recv_notify_publisher_);
    Subscriber* sub = reinterpret_cast<Subscriber*>(dds_sub_);
    DataReader* reader = reinterpret_cast<DataReader*>(dds_dbh_send_notify_reader_);
    DataWriter* writer = reinterpret_cast<DataWriter*>(dds_dbh_recv_notify_writer_);
    DataReader* info_reader = reinterpret_cast<DataReader*>(dds_dbh_info_reader_);
    Topic* send_notify_topic = reinterpret_cast<Topic*>(dds_dbh_send_notify_topic_);
    Topic* recv_notify_topic = reinterpret_cast<Topic*>(dds_dbh_recv_notify_topic_);
    Topic* info_topic = reinterpret_cast<Topic*>(dds_dbh_info_topic_);

    sub->delete_datareader(reader);
    participant->delete_topic(send_notify_topic);

    pub->delete_datawriter(writer);
    participant->delete_topic(recv_notify_topic);

    participant->delete_publisher(pub);

    sub->delete_datareader(info_reader);
    participant->delete_topic(info_topic);
}

extern "C" {
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapSendNotifyMsg();
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg();
extern const dalidl_message_type_support_t*
dalidl_typesupport_fastrtps_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapInfo();
}

bool DalFastddsDbhReliableReader::CreateDbhTopic()
{
    if ((origin_topic_name_.length() == 0) || (origin_topic_name_ == "")) {
        LOG_ERROR_WITH_LOCATION() << "origin topic name is empty" << std::endl;
        return false;
    }

    // !TODO more complex, use hash
    dds_dbh_send_notify_topic_name_ = origin_topic_name_ + "_dbh_send_notify";
    dds_dbh_recv_notify_topic_name_ = origin_topic_name_ + "_dbh_recv_notify";
    dds_dbh_info_topic_name_ = origin_topic_name_ + "_dbh_info";

    if (dds_participant_ == nullptr) {
        return false;
    }

    DomainParticipant* fastdds_participant_ =
        reinterpret_cast<DomainParticipant*>(dds_participant_);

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
    dds_dbh_send_notify_topic_ = fastdds_participant_->create_topic(
        dds_dbh_send_notify_topic_name_, send_notify_type_name, TOPIC_QOS_DEFAULT);
    if (dds_dbh_send_notify_topic_ == nullptr)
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
    dds_dbh_recv_notify_topic_ = fastdds_participant_->create_topic(
        dds_dbh_recv_notify_topic_name_, recv_notify_type_name, TOPIC_QOS_DEFAULT);
    if (dds_dbh_recv_notify_topic_ == nullptr)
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
    dds_dbh_info_topic_ = fastdds_participant_->create_topic(
        dds_dbh_info_topic_name_, dbh_info_type_name, TOPIC_QOS_DEFAULT);
    if (dds_dbh_info_topic_ == nullptr)
        return false;

    return true;
}

bool DalFastddsDbhReliableReader::CreateDbhInfoReader()
{
    DataReaderQos f_qos;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;
    f_qos.durability().kind = VOLATILE_DURABILITY_QOS;
    // default is PREALLOCATED_MEMORY_MODE in fastrtps v2.6.1, but when sending string, we can't
    // judge it's length so must permit realloc.
    f_qos.endpoint().history_memory_policy =
        eprosima::fastrtps::rtps::MemoryManagementPolicy::PREALLOCATED_WITH_REALLOC_MEMORY_MODE;

#ifdef DAL_FASTDDS_DATA_SHARING_DISABLED
    f_qos.data_sharing().off();
#endif

    Subscriber* sub = reinterpret_cast<Subscriber*>(dds_sub_);
    Topic* topic = reinterpret_cast<Topic*>(dds_dbh_info_topic_);

    auto dbh_info_listener = new DbhInfoReaderListener(dbh_info_ts_callbacks_, this);
    dds_dbh_info_reader_ =
        sub->create_datareader(topic, f_qos, dbh_info_listener, StatusMask::data_available());
    if (dds_dbh_info_reader_) {
        return true;
    }
    return false;
}

bool DalFastddsDbhReliableReader::CreateDbhRecvNotifyWriter()
{
    DomainParticipant* participant = reinterpret_cast<DomainParticipant*>(dds_participant_);
    Topic* topic = reinterpret_cast<Topic*>(dds_dbh_recv_notify_topic_);
    Publisher* pub = nullptr;
    if (dds_dbh_recv_notify_publisher_ == nullptr) {
        pub = participant->create_publisher(PUBLISHER_QOS_DEFAULT);
        dds_dbh_recv_notify_publisher_ = pub;
    } else {
        pub = reinterpret_cast<Publisher*>(dds_dbh_recv_notify_publisher_);
    }

    DataWriterListener* listener =
        reinterpret_cast<DataWriterListener*>(dds_dbh_recv_notify_writer_listener_);

    DataWriterQos* qos = static_cast<DataWriterQos*>(dds_dbh_recv_notify_writer_qos_);
    StatusMask* mask = static_cast<StatusMask*>(dds_dbh_recv_notify_writer_status_mask_);

    dds_dbh_recv_notify_writer_ = pub->create_datawriter(topic, *qos, listener, *mask);
    if (dds_dbh_recv_notify_writer_)
        return true;
    return false;
}

bool DalFastddsDbhReliableReader::CreateDbhSendNotifyReader()
{
    Subscriber* sub = reinterpret_cast<Subscriber*>(dds_sub_);
    Topic* topic = reinterpret_cast<Topic*>(dds_dbh_send_notify_topic_);
    DataReaderListener* listener =
        reinterpret_cast<DataReaderListener*>(dds_dbh_send_notify_reader_listener_);
    DataReaderQos* qos = static_cast<DataReaderQos*>(dds_dbh_send_notify_reader_qos_);
    StatusMask* mask = static_cast<StatusMask*>(dds_dbh_send_notify_reader_status_mask_);

    dds_dbh_send_notify_reader_ = sub->create_datareader(topic, *qos, listener, *mask);
    if (dds_dbh_send_notify_reader_) {
        return true;
    }
    return false;
}

bool DalFastddsDbhReliableReader::RecvDbhSendNotifyMsg(void* sample_info)
{
    SampleInfoSeq* info_seq = reinterpret_cast<SampleInfoSeq*>(sample_info);
    DataReader* reader = reinterpret_cast<DataReader*>(dds_dbh_send_notify_reader_);

    dal_fastrtps_shared_cpp::SerializedData sdata;
    sdata.type = dal_fastrtps_shared_cpp::FASTRTPS_SERIALIZED_DATA_TYPE_ROS_MESSAGE;
    sdata.data = &dbh_send_notify_msg_;
    sdata.impl = dbh_send_notify_msg_ts_callbacks_;
    eprosima::fastdds::dds::StackAllocatedSequence<void*, 1> data_values;
    const_cast<void**>(data_values.buffer())[0] = &sdata;
    if (ReturnCode_t::RETCODE_OK != reader->take(data_values, *info_seq, 1)) {
        return false;
    }

    // for debug
    if (is_debug_print_enabled_) {
        std::cout << "[dbh send notify reader <------]" << std::dec
                  << "  topic = " << dds_dbh_send_notify_topic_name_
                  << ", global_fd = " << dbh_send_notify_msg_.global_fd
                  << ", mmap_size = " << dbh_send_notify_msg_.mmap_size
                  << ", msg_size = " << dbh_send_notify_msg_.msg_size
                  << ", index = " << dbh_send_notify_msg_.index << ", UUID = ";
        for (const auto& byte : dbh_send_notify_msg_.uuid) {
            std::cout << std::hex << +byte << " ";  // 将每个字节转换为十六进制表示并打印
        }
        std::cout << std::dec << std::endl;
    }

    return true;
}
void DalFastddsDbhReliableReader::ParseDbhSendNotifyMsg()
{
    return;
}

void DalFastddsDbhReliableReader::SetDbhRecvNotifyMsg()
{
    memcpy(dbh_recv_notify_msg_.uuid.data(), dbh_send_notify_msg_.uuid.data(), UUID_LEN);
}

bool DalFastddsDbhReliableReader::GetMsgFromDbhBlock(void* msg)
{
    if (dbh_send_notify_msg_.global_fd == -1)
        return false;

    auto curr_block_ =
        GetDbhBlockFromMap(dbh_send_notify_msg_.global_fd, dbh_send_notify_msg_.mmap_size);
    if (curr_block_ == nullptr) {
        LOG_ERROR_WITH_LOCATION() << "GetDbhBlockFromMap failed" << std::endl;
        return false;
    }

    DmaBufHeapManager* h = DmaBufHeapManager::GetInstance();
    if (!h->SyncBlockReadMode(curr_block_)) {
        LOG_ERROR_WITH_LOCATION() << "SyncBlockReadMode failed" << std::endl;
        return false;
    }

    if (is_debug_print_enabled_) {
        std::cout << "[dbh send notify reader <------]"
                  << ", md5sum = ";
        dal_utils::PrintMD5(reinterpret_cast<uint8_t*>(curr_block_->ptr),
                            dbh_send_notify_msg_.msg_size);
    }

    eprosima::fastcdr::FastBuffer fastbuffer((char*)curr_block_->ptr,
                                             dbh_send_notify_msg_.msg_size);
    eprosima::fastcdr::Cdr deser(fastbuffer, eprosima::fastcdr::Cdr::DEFAULT_ENDIAN);
    const message_type_support_callbacks_t* callbacks =
        reinterpret_cast<const message_type_support_callbacks_t*>(msg_ts_callbacks_);
    MessageTypeSupport_cpp* ts = reinterpret_cast<MessageTypeSupport_cpp*>(msg_ts_);

    if (!ts->deserializeROSmessage(deser, msg, callbacks)) {
        LOG_ERROR_WITH_LOCATION() << "deserializeROSmessage failed" << std::endl;
        return false;
    }

    return true;
}

bool DalFastddsDbhReliableReader::SendDbhRecvNotifyMsg()
{
    InstanceHandle_t f_handle;
    dal_fastrtps_shared_cpp::SerializedData sdata;
    sdata.type = dal_fastrtps_shared_cpp::FASTRTPS_SERIALIZED_DATA_TYPE_ROS_MESSAGE;
    sdata.data = static_cast<void*>(&dbh_recv_notify_msg_);
    sdata.impl = dbh_recv_notify_msg_ts_callbacks_;

    DataWriter* writer = reinterpret_cast<DataWriter*>(dds_dbh_recv_notify_writer_);
    if (DAL_RETCODE_OK != writer->write(&sdata, f_handle)) {
        return false;
    }

    return true;
}