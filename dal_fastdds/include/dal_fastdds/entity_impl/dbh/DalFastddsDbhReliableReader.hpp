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

#ifndef _DAL_FASTDDS_DBH_RELIABLE_READER_HPP_
#define _DAL_FASTDDS_DBH_RELIABLE_READER_HPP_

#include "dal_dmabufheap/entity/DalDbhReader.hpp"
#include "dal_builtin/msg/dal_dma_buf_heap_recv_notify_msg.hpp"

using namespace eprosima::fastdds::dds;

class DalFastddsDbhReliableReader : public DalDbhReader
{
public:
    DalFastddsDbhReliableReader();
    ~DalFastddsDbhReliableReader();

protected:
    bool CreateDbhTopic() override;
    bool CreateDbhInfoReader() override;
    bool CreateDbhSendNotifyReader() override;
    bool CreateDbhRecvNotifyWriter() override;

    bool RecvDbhSendNotifyMsg(void* sample_info) override;
    void ParseDbhSendNotifyMsg() override;
    void SetDbhRecvNotifyMsg() override;
    bool GetMsgFromDbhBlock(void* msg) override;
    bool SendDbhRecvNotifyMsg() override;

private:
    dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg dbh_recv_notify_msg_;
};

#endif  // _DAL_FASTDDS_DBH_RELIABLE_READER_HPP_