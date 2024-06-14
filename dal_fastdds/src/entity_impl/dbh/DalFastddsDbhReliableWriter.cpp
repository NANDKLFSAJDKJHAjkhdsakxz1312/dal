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

#include <mutex>
#include <random>
#include <cstdint>
#include <thread>
#include <chrono>
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>
#include "dal_dmabufheap/DmaBufHeapManager.hpp"
#include "dal_dmabufheap/DbhNotifyMsgDef.hpp"
#include "dal_fastdds/entity_impl/dbh/DalFastddsDbhReliableWriter.hpp"
#include "dal_fastdds/utils/Uuid.hpp"
#include "dal_fastdds/utils/log.hpp"
#include "dal_utils/MD5Helper.hpp"

DalFastddsDbhReliableWriter::DalFastddsDbhReliableWriter() {}

DalFastddsDbhReliableWriter::~DalFastddsDbhReliableWriter()
{
    // !TODO: do it outside
    // if (writer_dbh_listener_)
    //     delete writer_dbh_listener_;
    // if (reader_dbh_listener_)
    //     delete reader_dbh_listener_;
    if (!SendCloseFdsDbhInfo()) {
        LOG_ERROR_WITH_LOCATION() << "SendCloseFdsDbhInfo failed" << std::endl;
    }

    if (!is_builtin_entities_created_.load())
        return;

    DomainParticipant* participant = reinterpret_cast<DomainParticipant*>(dds_participant_);
    Publisher* pub = reinterpret_cast<Publisher*>(dds_pub_);
    Subscriber* sub = reinterpret_cast<Subscriber*>(dds_dbh_recv_notify_subscriber_);
    DataWriter* writer = reinterpret_cast<DataWriter*>(dds_dbh_send_notify_writer_);
    DataWriter* info_writer = reinterpret_cast<DataWriter*>(dds_dbh_info_writer_);
    DataReader* reader = reinterpret_cast<DataReader*>(dds_dbh_recv_notify_reader_);
    Topic* send_notify_topic = reinterpret_cast<Topic*>(dds_dbh_send_notify_topic_);
    Topic* recv_notify_topic = reinterpret_cast<Topic*>(dds_dbh_recv_notify_topic_);
    Topic* info_topic = reinterpret_cast<Topic*>(dds_dbh_info_topic_);

    pub->delete_datawriter(writer);
    pub->delete_datawriter(info_writer);
    sub->delete_datareader(reader);

    participant->delete_subscriber(sub);

    participant->delete_topic(send_notify_topic);
    participant->delete_topic(recv_notify_topic);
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

bool DalFastddsDbhReliableWriter::CreateDbhTopic()
{
    if (origin_topic_name_.length() == 0 || origin_topic_name_ == "") {
        LOG_ERROR_WITH_LOCATION() << "origin topic name is empty" << std::endl;
        return false;
    }
    // !TODO more complex, use hash
    dds_dbh_send_notify_topic_name_ = origin_topic_name_ + "_dbh_send_notify";
    dds_dbh_recv_notify_topic_name_ = origin_topic_name_ + "_dbh_recv_notify";
    dds_dbh_info_topic_name_ = origin_topic_name_ + "_dbh_info";

    if (!dds_participant_) {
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
    if (!dds_dbh_send_notify_topic_)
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
    if (!dds_dbh_recv_notify_topic_)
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
    if (!dds_dbh_info_topic_)
        return false;

    return true;
}

bool DalFastddsDbhReliableWriter::CreateDbhInfoWriter()
{
    DataWriterQos f_qos;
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

    Publisher* pub = reinterpret_cast<Publisher*>(dds_pub_);
    Topic* topic = reinterpret_cast<Topic*>(dds_dbh_info_topic_);

    dds_dbh_info_writer_ = pub->create_datawriter(topic, f_qos, nullptr, StatusMask::none());
    if (dds_dbh_info_writer_) {
        return true;
    }
    return false;
}

bool DalFastddsDbhReliableWriter::CreateDbhSendNotifyWriter()
{
    Publisher* pub = reinterpret_cast<Publisher*>(dds_pub_);
    Topic* topic = reinterpret_cast<Topic*>(dds_dbh_send_notify_topic_);
    DataWriterListener* listener =
        reinterpret_cast<DataWriterListener*>(dds_dbh_send_notify_writer_listener_);
    DataWriterQos* qos = static_cast<DataWriterQos*>(dds_dbh_send_notify_writer_qos_);
    StatusMask* mask = static_cast<StatusMask*>(dds_dbh_send_notify_writer_status_mask_);

    //     // !TODO: do it outside.
    //     if (dbh_send_notify_writer_listener_) {
    //         writer_dbh_listener_ = new DataWriterListenerImplDbhExtend(
    //             dbh_send_notify_writer_listener_->GetCallbacks(),
    //             dbh_send_notify_writer_status_mask_);
    //     } else {
    //         dal_datawriter_listener_callbacks_t callbacks_;
    //         memset(&callbacks_, 0, sizeof(dal_datawriter_listener_callbacks_t));
    //         writer_dbh_listener_ =
    //             new DataWriterListenerImplDbhExtend(callbacks_,
    //             dbh_send_notify_writer_status_mask_);
    //     }

    //     // !TODO listener
    //     dbh_send_notify_writer_ = fastdds_pub_->create_datawriter(
    //         dbh_send_notify_topic_, f_qos, writer_dbh_listener_,
    //         dbh_send_notify_writer_status_mask_);
    //     if (dbh_send_notify_writer_) {
    //         return true;
    //     }
    //     return false;

 

    dds_dbh_send_notify_writer_ = pub->create_datawriter(topic, *qos, listener, *mask);
    if (dds_dbh_send_notify_writer_) {
        return true;
    }
    return false;
}

bool DalFastddsDbhReliableWriter::CreateDbhRecvNotifyReader()
{
    if (!ringbuffer_) {
        ringbuffer_ = new BufferDescriptorRingBuffer(RINGBUFFER_LEN);
    }

    DomainParticipant* participant = reinterpret_cast<DomainParticipant*>(dds_participant_);
    Subscriber* sub = participant->create_subscriber(SUBSCRIBER_QOS_DEFAULT);
    dds_dbh_recv_notify_subscriber_ = sub;
    Topic* topic = reinterpret_cast<Topic*>(dds_dbh_recv_notify_topic_);
    DataReaderQos* qos = static_cast<DataReaderQos*>(dds_dbh_recv_notify_reader_qos_);
    StatusMask* mask = static_cast<StatusMask*>(dds_dbh_recv_notify_reader_status_mask_);

    DataReaderListener* listener =
        reinterpret_cast<DataReaderListener*>(dds_dbh_recv_notify_reader_listener_);

    dds_dbh_recv_notify_reader_ = sub->create_datareader(topic, *qos, listener, *mask);
    if (dds_dbh_recv_notify_reader_)
        return true;
    return false;
}

bool DalFastddsDbhReliableWriter::WriteSendInfoMsg()
{
    InstanceHandle_t f_handle;
    dal_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = static_cast<void*>(&dbh_info_msg_);
    sdata.impl = dbh_info_ts_callbacks_;

    DataWriter* writer = reinterpret_cast<DataWriter*>(dds_dbh_info_writer_);
    if (DAL_RETCODE_OK != writer->write(&sdata, f_handle)) {
        LOG_ERROR_WITH_LOCATION() << "dbh info writer write failed. " << std::endl;
        return false;
    }
    return true;
}

bool DalFastddsDbhReliableWriter::WriteSendNotifyMsg()
{
    InstanceHandle_t f_handle;
    dal_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = static_cast<void*>(&dbh_send_notify_msg_);
    sdata.impl = dbh_send_notify_msg_ts_callbacks_;

    DataWriter* writer = reinterpret_cast<DataWriter*>(dds_dbh_send_notify_writer_);
    if (DAL_RETCODE_OK != writer->write(&sdata, f_handle)) {
        return false;
    }
    return true;
}

bool DalFastddsDbhReliableWriter::Write(void* msg)
{
    if (!InitRingBuffer(msg)) {
        LOG_ERROR_WITH_LOCATION() << "init ring buffer failed." << std::endl;
    }

    if (!CheckResize(msg)) {
        LOG_ERROR_WITH_LOCATION() << "check resize failed." << std::endl;
    }

    DataWriter* writer = reinterpret_cast<DataWriter*>(dds_dbh_send_notify_writer_);
    auto guid = writer->guid();

    {
        std::lock_guard<std::mutex> lock(ringbuffer_->ringbuffer_mutex_);

        // serialize msg to block with extra copy.
        auto& buffer_desc_ = ringbuffer_->buffer_[ringbuffer_->GetWriteIndex()];
        auto& block_tmp_ = ringbuffer_->buffer_[ringbuffer_->GetWriteIndex()].dbh_block_;

        eprosima::fastrtps::rtps::SerializedPayload_t payload;
        payload.max_size = block_tmp_.size;
        payload.data = reinterpret_cast<uint8_t*>(block_tmp_.ptr);
        eprosima::fastcdr::FastBuffer fastbuffer(reinterpret_cast<char*>(payload.data),
                                                 payload.max_size);
        eprosima::fastcdr::Cdr ser(
            fastbuffer, eprosima::fastcdr::Cdr::DEFAULT_ENDIAN, eprosima::fastcdr::Cdr::DDS_CDR);

        MessageTypeSupport_cpp* ts = reinterpret_cast<MessageTypeSupport_cpp*>(msg_ts_);
        if (ts->serializeROSmessage(msg, ser, msg_ts_callbacks_)) {
            payload.encapsulation =
                ser.endianness() == eprosima::fastcdr::Cdr::BIG_ENDIANNESS ? CDR_BE : CDR_LE;
            payload.length = (uint32_t)ser.getSerializedDataLength();
        } else {
            LOG_ERROR_WITH_LOCATION() << "serializeROSmessage failed." << std::endl;
            return false;
        }

        if (is_debug_print_enabled_) {
            std::cout << "[dbh send notify writer ------>] md5sum = ";
            dal_utils::PrintMD5(payload.data, estimated_size);
        }

        // sync
        DmaBufHeapManager* h = DmaBufHeapManager::GetInstance();
        h->SyncBlockWriteMode(&block_tmp_);

        // avoid segment fault when SerializedPayload_t destructor is called.
        payload.data = nullptr;

        uint8_t uuid[UUID_LEN];
        GenUUID(uuid);

        // set BufferDescriptor
        buffer_desc_.ref_cnt_.store(matched_readers_cnt_map_.Get(guid));
        buffer_desc_.ref_cnt_initial_ = buffer_desc_.ref_cnt_.load();
        memcpy(buffer_desc_.uuid_, uuid, UUID_LEN);

        // set send notify msg.
        dbh_send_notify_msg_.msg_size = estimated_size;
        dbh_send_notify_msg_.global_fd = block_tmp_.global_fd;
        dbh_send_notify_msg_.mmap_size = block_tmp_.size;
        memcpy(dbh_send_notify_msg_.uuid.data(), uuid, UUID_LEN);

        if (!WriteSendNotifyMsg()) {
            std::cout << "dbh send notify writer write failed. " << std::endl;
            return false;
        }

        // for debug
        if (is_debug_print_enabled_) {
            std::cout << "[dbh send notify writer ------>]" << std::dec
                      << "  topic = " << dds_dbh_send_notify_topic_name_
                      << ", initial matched reader cnt = " << buffer_desc_.ref_cnt_.load()
                      << ", global_fd = " << dbh_send_notify_msg_.global_fd
                      << ", mmap_size = " << dbh_send_notify_msg_.mmap_size
                      << ", msg_size = " << dbh_send_notify_msg_.msg_size
                      << ", index = " << dbh_send_notify_msg_.index << ", UUID = ";
            for (const auto& byte : dbh_send_notify_msg_.uuid) {
                std::cout << std::hex << +byte << " ";  // 将每个字节转换为十六进制表示并打印
            }
            std::cout << std::dec << std::endl;
        }
    }

    uint32_t cnt = WRITE_TIMEOUT;
    while (cnt--) {
        auto& buffer_desc_ = ringbuffer_->buffer_[ringbuffer_->GetWriteIndex()];

        // Get matched_reader cnt now and compare initial matched reader cnt.
        uint32_t cur_matched_reader_cnt = matched_readers_cnt_map_.Get(guid);
        uint32_t expected_ref_cnt = buffer_desc_.ref_cnt_initial_ - cur_matched_reader_cnt;

        {
            std::lock_guard<std::mutex> lock(ringbuffer_->ringbuffer_mutex_);
            if (buffer_desc_.ref_cnt_.load() <= expected_ref_cnt) {
                break;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    // whatever recved enough recv_notify_msg from listeners, writer_p always add
    ringbuffer_->writer_p_++;

    return true;
}

void DalFastddsDbhReliableWriter::GenUUID(uint8_t* ptr)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint8_t> dis(0, 255);

    for (int i = 0; i < UUID_LEN; ++i) {
        ptr[i] = dis(gen);
    }
}