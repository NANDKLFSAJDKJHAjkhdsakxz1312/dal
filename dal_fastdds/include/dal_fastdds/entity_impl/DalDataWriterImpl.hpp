/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_
#define _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_

#include "dal_fastdds/listener_impl/DataWriterListenerImpl.hpp"
#include "dal_fastdds/dbh/DalDbhWriter.hpp"

#include <fastdds/dds/publisher/DataWriter.hpp>

using namespace eprosima::fastdds::dds;

class DalDataWriterImpl
{
public:
enum class WriterType
{
    DDS_WRITER,
    DBH_WRITER,
    MIX_WRITER
};

public:
    explicit DalDataWriterImpl(DataWriter* fastdds_datawriter, DataWriterListenerImpl* listener);
    ~DalDataWriterImpl();

    DataWriter*& FastddsDataWriter();
    void SetFastddsDataWriter(DataWriter* fastdds_datawriter);
    Publisher*& FastddsPublisher();
    void SetFastddsPublisher(Publisher*& publisher);
    DomainParticipant*& FastddsDomainParticipant();
    void SetFastddsDomainParticipant(DomainParticipant*& participant);
    void SetTypeSupport(const void* type_support);

    ReturnCode_t DDSWrite(void* data, const InstanceHandle_t& instance_handle);
    ReturnCode_t DBHWrite(void* data, const InstanceHandle_t& instance_handle);

    WriterType type_ = WriterType::DDS_WRITER;

    // used for dmabufheap transfer
    DalDbhWriter* dbh_writer_ = nullptr;

private:
    DataWriterListenerImpl* listener_ = nullptr;
    DataWriter* fastdds_datawriter_ = nullptr;
    Publisher* fastdds_pub_ = nullptr;
    DomainParticipant* fastdds_participant_ = nullptr;
    const void* type_support_ = nullptr;
};

#endif  // _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_
