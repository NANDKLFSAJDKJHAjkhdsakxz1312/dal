/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_cyclonedds/entity_impl/DalDataReaderImpl.hpp"

DalDataReaderImpl::DalDataReaderImpl(dds_entity_t cyclone_datareader,
                                     DataReaderListenerImpl* listener)
{
    cyclone_datareader_ = cyclone_datareader;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalDataReaderImpl::~DalDataReaderImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

dds_entity_t DalDataReaderImpl::CycloneddsDataReader()
{
    return cyclone_datareader_;
}