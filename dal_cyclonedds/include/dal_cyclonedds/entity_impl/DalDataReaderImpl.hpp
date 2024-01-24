/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_DAL_DATAREADER_IMPL_HPP_
#define _DAL_CYCLONEDDS_DAL_DATAREADER_IMPL_HPP_

#include "dds/dds.h"
#include "dal_cyclonedds/utils/ReferenceCount.hpp"
#include "dal_cyclonedds/listener_impl/DataReaderListenerImpl.hpp"

class DalDataReaderImpl
{
public:
    explicit DalDataReaderImpl(dds_entity_t cyclone_datareader, DataReaderListenerImpl* listener);
    ~DalDataReaderImpl();

    dds_entity_t CycloneddsDataReader();
    dds_entity_t CycloneddsDataReaderCondition();
private:
    DataReaderListenerImpl* listener_ = nullptr;
    dds_entity_t cyclone_datareader_ = -1;
};

#endif  // _DAL_CYCLONEDDS_DAL_DATAREADER_IMPL_HPP_
