/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_DAL_DATAWRITER_IMPL_HPP_
#define _DAL_CYCLONEDDS_DAL_DATAWRITER_IMPL_HPP_

#include "dds/dds.h"
#include "dal_cyclonedds/utils/ReferenceCount.hpp"
#include "dal_cyclonedds/listener_impl/DataWriterListenerImpl.hpp"

class DalDataWriterImpl
{
public:
    explicit DalDataWriterImpl(dds_entity_t cyclone_datawriter, DataWriterListenerImpl* listener);
    ~DalDataWriterImpl();

    dds_entity_t CycloneddsDataWriter();

private:
    DataWriterListenerImpl* listener_ = nullptr;
    dds_entity_t cyclone_datawriter_ = -1;
};

#endif  // _DAL_CYCLONEDDS_DAL_DATAWRITER_IMPL_HPP_
