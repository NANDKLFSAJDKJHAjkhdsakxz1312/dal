/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DBH_RELIABLE_READER_HPP_
#define _DAL_FASTDDS_DBH_RELIABLE_READER_HPP_

#include "dal_fastdds/dbh/DalDbhReader.hpp"
#include "dal_builtin/msg/dal_dma_buf_heap_recv_notify_msg.hpp"

using namespace eprosima::fastdds::dds;

class DalDbhReliableReader : public DalDbhReader
{
public:
    DalDbhReliableReader();
    ~DalDbhReliableReader();
protected:
    bool CreateDbhSendNotifyReader() override;
    bool CreateDbhRecvNotifyWriter() override;
    bool SendDbhRecvNotifyMsg() override;
    void SetDbhRecvNotifyMsg() override;

private:
    dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg dbh_recv_notify_msg_;
};

#endif  // _DAL_FASTDDS_DBH_RELIABLE_READER_HPP_