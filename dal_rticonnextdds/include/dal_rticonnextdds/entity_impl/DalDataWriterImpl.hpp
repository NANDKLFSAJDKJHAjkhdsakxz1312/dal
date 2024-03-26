/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_DAL_DATAWRITER_IMPL_HPP_
#define _DAL_RTICONNEXTDDS_DAL_DATAWRITER_IMPL_HPP_

#include "ndds/ndds_c.h"
#include "dal_rticonnextdds/utils/ReferenceCount.hpp"
#include "dal_rticonnextdds/listener_impl/DataWriterListenerImpl.hpp"


class DalDataWriterImpl
{
public:
    DalDataWriterImpl() = delete;
    explicit DalDataWriterImpl(DDS_DataWriter *rti_writer, DataWriterListenerImpl* listener);
    ~DalDataWriterImpl();

    DDS_DataWriter *RtiddsDataWriter();
    

private:
    DataWriterListenerImpl* listener_ = nullptr;
    DDS_DataWriter *rti_writer_ = nullptr;
};

#endif  // _DAL_RTICONNEXTDDS_DAL_DATAWRITER_IMPL_HPP_
