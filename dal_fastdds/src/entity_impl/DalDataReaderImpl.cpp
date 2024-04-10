/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/entity_impl/DalDataReaderImpl.hpp"
#include "dal_fastrtps_cpp/type_support_common.hpp"
#include "dal_builtin/msg/dal_dma_buf_heap_recv_notify_msg.hpp"
#include <fastdds/dds/publisher/Publisher.hpp>

DalDataReaderImpl::DalDataReaderImpl(DataReader* fastdds_datareader,
                                     DataReaderListenerImpl* listener)
{
    fastdds_datareader_ = fastdds_datareader;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalDataReaderImpl::~DalDataReaderImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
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
    
    return CreateDbhTopic(topic_name) && CreateDbhSendNotifyReader() &&
        CreateDbhRecvNotifyWriter();
}

extern "C" {
extern const dalidl_message_type_support_t * 
    dalidl_typesupport_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapSendNotifyMsg();
extern const dalidl_message_type_support_t * 
    dalidl_typesupport_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg();
}

bool DalDataReaderImpl::CreateDbhTopic(const std::string& topic_name)
{
    // !TODO more complex, use hash
    dbh_send_notify_topic_name_ = topic_name + "_dbh_send_notify";
    dbh_recv_notify_topic_name_ = topic_name + "_dbh_recv_notify";

    auto participant = FastddsDomainParticipant();

    const dalidl_message_type_support_t* send_notify_ts_handles =
        dalidl_typesupport_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapSendNotifyMsg();
    const dalidl_message_type_support_t* send_notify_ts_handle = 
        get_message_typesupport_handle(send_notify_ts_handles, DAL_FASTRTPS_CPP_TYPESUPPORT_CPP);
    auto send_notify_callbacks = static_cast<const message_type_support_callbacks_t*>(send_notify_ts_handle->data);
    std::string send_notify_type_name = _create_type_name(send_notify_callbacks);
    auto send_notify_tsupport = new (std::nothrow) MessageTypeSupport_cpp(send_notify_callbacks);
    auto send_notify_ts = new TypeSupport(send_notify_tsupport);
    send_notify_ts->register_type(participant);
    dbh_send_notify_topic_ = participant->create_topic(dbh_send_notify_topic_name_, send_notify_type_name, TOPIC_QOS_DEFAULT);
    if (!dbh_send_notify_topic_)
        return false;
    
    const dalidl_message_type_support_t* recv_notify_ts_handles =
        dalidl_typesupport_cpp__get_message_type_support_handle__dal_builtin__msg__DalDmaBufHeapRecvNotifyMsg();
    const dalidl_message_type_support_t* recv_notify_ts_handle = 
        get_message_typesupport_handle(recv_notify_ts_handles, DAL_FASTRTPS_CPP_TYPESUPPORT_CPP);
    auto recv_notify_callbacks = static_cast<const message_type_support_callbacks_t*>(recv_notify_ts_handle->data);
    std::string recv_notify_type_name = _create_type_name(recv_notify_callbacks);
    auto recv_notify_tsupport = new (std::nothrow) MessageTypeSupport_cpp(recv_notify_callbacks);
    auto recv_notify_ts = new TypeSupport(recv_notify_tsupport);
    recv_notify_ts->register_type(participant);
    dbh_recv_notify_topic_ = participant->create_topic(dbh_recv_notify_topic_name_, recv_notify_type_name, TOPIC_QOS_DEFAULT);
    if (!dbh_recv_notify_topic_)
        return false;

    return true;
}

bool DalDataReaderImpl::CreateDbhRecvNotifyWriter()
{
    auto participant = FastddsDomainParticipant();
    auto publisher = participant->create_publisher(PUBLISHER_QOS_DEFAULT);

    DataWriterQos f_qos;
    f_qos.durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;

    // !TODO listener
    dbh_recv_notify_writer_ = publisher->create_datawriter(dbh_recv_notify_topic_, f_qos, nullptr, StatusMask::all());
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
    dbh_send_notify_reader_ = subscriber->create_datareader(dbh_send_notify_topic_, f_qos, nullptr, StatusMask::all());
    if (dbh_send_notify_reader_)
        return true;
    return false;
}