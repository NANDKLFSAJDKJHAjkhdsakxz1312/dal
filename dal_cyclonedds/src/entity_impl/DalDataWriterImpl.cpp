/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_cyclonedds/entity_impl/DalDataWriterImpl.hpp"

DalDataWriterImpl::DalDataWriterImpl(dds_entity_t cyclone_datawriter,
                                     DataWriterListenerImpl* listener)
{
    cyclone_datawriter_ = cyclone_datawriter;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalDataWriterImpl::~DalDataWriterImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

dds_entity_t DalDataWriterImpl::CycloneddsDataWriter()
{
    return cyclone_datawriter_;
}