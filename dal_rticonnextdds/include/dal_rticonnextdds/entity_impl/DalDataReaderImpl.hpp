/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_DAL_DATAREADER_IMPL_HPP_
#define _DAL_RTICONNEXTDDS_DAL_DATAREADER_IMPL_HPP_

#include "ndds/ndds_c.h"
#include "dal/status.h"
#include "dal_rticonnextdds/utils/ReferenceCount.hpp"
#include "dal_rticonnextdds/listener_impl/DataReaderListenerImpl.hpp"

typedef struct DDS_SampleInfo DDS_SampleInfo;


class DalDataReaderImpl
{
public:
    explicit DalDataReaderImpl(DDS_DataReader *rti_reader, DataReaderListenerImpl* listener);
    ~DalDataReaderImpl();

    DDS_DataReader *RtiDataReader();

private:
    DataReaderListenerImpl* listener_ = nullptr;
    DDS_DataReader *rti_reader_ = nullptr;
};

#endif  // _DAL_RTICONNEXTDDS_DAL_DATAREADER_IMPL_HPP_
