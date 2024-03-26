/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/entity_impl/DalDataWriterImpl.hpp"

DalDataWriterImpl::DalDataWriterImpl(DataWriter* fastdds_datawriter,
                                     DataWriterListenerImpl* listener)
{
    fastdds_datawriter_ = fastdds_datawriter;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalDataWriterImpl::~DalDataWriterImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

DataWriter*& DalDataWriterImpl::FastddsDataWriter()
{
    return fastdds_datawriter_;
}