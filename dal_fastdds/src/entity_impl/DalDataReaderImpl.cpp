/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/entity_impl/DalDataReaderImpl.hpp"

DalDataReaderImpl::DalDataReaderImpl(DataReader* fastdds_datareader,
                                     DataReaderListenerImpl* listener)
{
    fastdds_datareader_ = fastdds_datareader;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

DalDataReaderImpl::~DalDataReaderImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

DataReader*& DalDataReaderImpl::FastddsDataReader()
{
    return fastdds_datareader_;
}