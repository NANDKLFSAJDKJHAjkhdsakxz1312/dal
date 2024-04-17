/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DBH_RELIABLE_WRITER_HPP_
#define _DAL_FASTDDS_DBH_RELIABLE_WRITER_HPP_

#include "dal_fastdds/dbh/DalDbhWriter.hpp"
#include "dal_fastdds/listener_impl/DataWriterListenerImplDbhExtend.hpp"

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>

using namespace eprosima::fastdds::dds;

class DalDbhReliableWriter : public DalDbhWriter
{
public:
    DalDbhReliableWriter();
    ~DalDbhReliableWriter();

    bool CreateDbhSendNotifyWriter() override;
    bool CreateDbhRecvNotifyReader() override;
    bool Write(void* msg) override;

private:
    bool WriteMsgToDbhBlock(void* msg);
    bool SendSendNotifyMsg();

private:
    DataWriterListenerImplDbhExtend* writer_dbh_listener_ = nullptr;

};

#endif  // _DAL_FASTDDS_DBH_RELIABLE_WRITER_HPP_