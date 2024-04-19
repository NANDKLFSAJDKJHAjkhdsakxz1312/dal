/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DBH_RELIABLE_WRITER_HPP_
#define _DAL_FASTDDS_DBH_RELIABLE_WRITER_HPP_

#include "dal_fastdds/dbh/DalDbhWriter.hpp"
#include "dal_dmabufheap/BufferDescriptorRingBuffer.hpp"
#include "dal_fastdds/listener_impl/DataWriterListenerImplDbhExtend.hpp"
#include "dal_fastdds/listener_impl/DataReaderListenerImplDbhExtend.hpp"

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>

using namespace eprosima::fastdds::dds;

class DalDbhReliableWriter : public DalDbhWriter
{
public:
    const static uint32_t RINGBUFFER_LEN = 5;
    const static uint32_t WRITE_TIMEOUT = 100;

    DalDbhReliableWriter();
    ~DalDbhReliableWriter();

    bool CreateDbhSendNotifyWriter() override;
    bool CreateDbhRecvNotifyReader() override;
    bool Write(void* msg) override;

private:
    void GenUUID(uint8_t* ptr);

private:
    DataWriterListenerImplDbhExtend* writer_dbh_listener_ = nullptr;
    DataReaderListenerImplDbhExtend* reader_dbh_listener_ = nullptr;
    dal_dmabufheap::BufferDescriptorRingBuffer* ringbuffer_ = nullptr;
};

#endif  // _DAL_FASTDDS_DBH_RELIABLE_WRITER_HPP_