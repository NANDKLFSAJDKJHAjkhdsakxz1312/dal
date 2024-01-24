/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_
#define _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_

#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/listener_impl/DataReaderListenerImpl.hpp"
#include <fastdds/dds/subscriber/DataReader.hpp>

using namespace eprosima::fastdds::dds;

class DalDataReaderImpl
{
public:
    explicit DalDataReaderImpl(DataReader* fastdds_datareader, DataReaderListenerImpl* listener);
    ~DalDataReaderImpl();

    DataReader*& FastddsDataReader();

private:
    DataReaderListenerImpl* listener_ = nullptr;
    DataReader* fastdds_datareader_ = nullptr;
};

#endif  // _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_
