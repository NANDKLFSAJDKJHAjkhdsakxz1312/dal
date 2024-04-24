/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_
#define _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_

#include "fastdds/dds/core/StackAllocatedSequence.hpp"
#include "dal_fastdds/listener_impl/DataReaderListenerImpl.hpp"
#include "dal_fastdds/dbh/DalDbhReader.hpp"

using namespace eprosima::fastdds::dds;

class DalDataReaderImpl
{
public:
enum class ReaderType
{
    DDS_READER,
    DBH_READER,
    MIX_READER
};
public:
    explicit DalDataReaderImpl(DataReader* fastdds_datareader, DataReaderListenerImpl* listener);
    ~DalDataReaderImpl();

    DataReader*& FastddsDataReader();
    void SetFastddsDataReader(DataReader* fastdds_datareader);
    Subscriber*& FastddsSubscriber();
    void SetFastddsSubscriber(Subscriber*& subscriber);
    DomainParticipant*& FastddsDomainParticipant();
    void SetFastddsDomainParticipant(DomainParticipant*& participant);
    void SetTypeSupport(const void* type_support);

    ReturnCode_t DDSTake(void* data, SampleInfoSeq& info);
    ReturnCode_t DDSRead(void* data, SampleInfoSeq& info);
    ReturnCode_t DBHTake(void* data, SampleInfoSeq& info);

    ReaderType type_ = ReaderType::DDS_READER;

    // used for dmabufheap transfer
    DalDbhReader* dbh_reader_ = nullptr;
private:
    DataReaderListenerImpl* listener_ = nullptr;
    DataReader* fastdds_datareader_ = nullptr;
    Subscriber* fastdds_sub_ = nullptr;
    DomainParticipant* fastdds_participant_ = nullptr;
    const void* type_support_ = nullptr;
};

#endif  // _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_
