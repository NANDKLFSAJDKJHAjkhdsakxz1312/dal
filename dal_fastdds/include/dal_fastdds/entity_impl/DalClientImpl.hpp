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

#ifndef _DAL_FASTDDS_DAL_CLIENT_IMPL_HPP_
#define _DAL_FASTDDS_DAL_CLIENT_IMPL_HPP_

#include <mutex>
#include <atomic>
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include "dalidl_typesupport_fastrtps_cpp/message_type_support.h"

#ifdef DAL_ENABLE_DMABUFHEAP
#include "dal_dmabufheap/entity/DalDbhClient.hpp"
#endif

using namespace eprosima::fastdds::dds;

class ClientRespReaderListenerImpl;
class ClientReqWriterListenerImpl;
#ifdef DAL_ENABLE_DMABUFHEAP
class DbhClientReqWriterListenerImpl;
class DbhClientRespReaderListenerImpl;
#endif

class DalClientImpl
{
public:
    enum class ClientType
    {
        DDS_CLIENT,
        DBH_CLIENT,
        MIX_CLIENT
    };

    explicit DalClientImpl(std::string service_name,
                           const message_type_support_callbacks_t* req_ts,
                           const message_type_support_callbacks_t* resp_ts);
    ~DalClientImpl();
    bool Clear();

    DomainParticipant* GetParticipant();
    void SetParticipant(DomainParticipant* participant);
    Publisher* GetCSPublisher();
    void SetCSPublisher(Publisher* publisher);
    Subscriber* GetCSSubscriber();
    void SetCSSubscriber(Subscriber* subscriber);
    DataWriter* GetReqWriter();
    void SetReqWriter(DataWriter* req_writer);
    DataReader* GetRespReader();
    void SetRespReader(DataReader* resp_reader);

    bool GetFastddsReqType(TopicDescription*& topic, TypeSupport& type);
    bool GetFastddsRespType(TopicDescription*& topic, TypeSupport& type);
    bool GetFastddsReqTopic(TopicDescription*& topic_desc);
    bool GetFastddsRespTopic(TopicDescription*& topic_desc);

    ClientType type_ = ClientType::DDS_CLIENT;

#ifdef DAL_ENABLE_DMABUFHEAP
    DalDbhClient* dbh_client = nullptr;
    std::atomic_size_t dbh_req_writer_matched_count_;
    std::atomic_size_t dbh_resp_reader_matched_count_;
    DbhClientRespReaderListenerImpl* dbh_resp_reader_listener_;
    DbhClientReqWriterListenerImpl* dbh_req_writer_listener_;
#endif

public:
    std::atomic_size_t req_writer_matched_count_;
    std::atomic_size_t resp_reader_matched_count_;
    ClientRespReaderListenerImpl* resp_reader_listener_;
    ClientReqWriterListenerImpl* req_writer_listener_;

    TypeSupport req_fastdds_type_;
    TypeSupport resp_fastdds_type_;

    const message_type_support_callbacks_t* req_ts_;
    const message_type_support_callbacks_t* resp_ts_;

public:
    DomainParticipant* f_participant_;
    Publisher* f_cs_publisher_;
    Subscriber* f_cs_subscriber_;
    DataWriter* f_req_writer_;
    DataReader* f_resp_reader_;

    std::string req_type_name_;
    std::string resp_type_name_;
    std::string req_topic_name_;
    std::string resp_topic_name_;

    std::mutex mutex_;
};

#endif  // _DAL_FASTDDS_DAL_CLIENT_IMPL_HPP_