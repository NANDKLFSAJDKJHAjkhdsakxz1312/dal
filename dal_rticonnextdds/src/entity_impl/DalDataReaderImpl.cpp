/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_rticonnextdds/entity_impl/DalDataReaderImpl.hpp"

DalDataReaderImpl::DalDataReaderImpl(DDS_DataReader *rit_reader,
                                     DataReaderListenerImpl* listener)
{
    this->rti_reader_ = rit_reader;
    this->listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalDataReaderImpl::~DalDataReaderImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_DataReader* DalDataReaderImpl::RtiDataReader()
{
    return this->rti_reader_;
}
