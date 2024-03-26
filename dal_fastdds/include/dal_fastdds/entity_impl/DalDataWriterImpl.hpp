/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_
#define _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_

#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/listener_impl/DataWriterListenerImpl.hpp"
#include <fastdds/dds/publisher/DataWriter.hpp>

using namespace eprosima::fastdds::dds;

class DalDataWriterImpl
{
public:
    explicit DalDataWriterImpl(DataWriter* fastdds_datawriter, DataWriterListenerImpl* listener);
    ~DalDataWriterImpl();

    DataWriter*& FastddsDataWriter();

private:
    DataWriterListenerImpl* listener_ = nullptr;
    DataWriter* fastdds_datawriter_ = nullptr;
};

#endif  // _DAL_FASTDDS_DAL_DATAWRITER_IMPL_HPP_
