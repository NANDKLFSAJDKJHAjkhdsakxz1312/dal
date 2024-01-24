/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_rticonnextdds/entity_impl/DalDataWriterImpl.hpp"

DalDataWriterImpl::DalDataWriterImpl(DDS_DataWriter *rti_writer,
                                     DataWriterListenerImpl* listener)
{
    this->rti_writer_ = rti_writer;
    this->listener_ = listener;
    if (this->listener_)
        this->listener_->ref_count_.Increase();
}

DalDataWriterImpl::~DalDataWriterImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_DataWriter* DalDataWriterImpl::RtiddsDataWriter()
{
    return this->rti_writer_;
}

