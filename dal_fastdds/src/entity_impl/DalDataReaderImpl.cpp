/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/entity_impl/DalDataReaderImpl.hpp"
#include "dal_fastrtps_cpp/type_support_common.hpp"

DalDataReaderImpl::DalDataReaderImpl(DataReader* fastdds_datareader,
                                     DataReaderListenerImpl* listener)
{
    fastdds_datareader_ = fastdds_datareader;
    listener_ = listener;
}

DalDataReaderImpl::~DalDataReaderImpl()
{
    if (dbh_reader_)
        delete dbh_reader_;
}

DataReader*& DalDataReaderImpl::FastddsDataReader()
{
    return fastdds_datareader_;
}

void DalDataReaderImpl::SetFastddsDataReader(DataReader* fastdds_datareader)
{
    fastdds_datareader_ = fastdds_datareader;
}

Subscriber*& DalDataReaderImpl::FastddsSubscriber()
{
    return fastdds_sub_;
}

void DalDataReaderImpl::SetFastddsSubscriber(Subscriber*& subscriber)
{
    fastdds_sub_ = subscriber;
}

DomainParticipant*& DalDataReaderImpl::FastddsDomainParticipant()
{
    return fastdds_participant_;
}

void DalDataReaderImpl::SetFastddsDomainParticipant(DomainParticipant*& participant)
{
    fastdds_participant_ = participant;
}
