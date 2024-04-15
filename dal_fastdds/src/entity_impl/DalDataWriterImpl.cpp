/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_builtin/msg/dal_dma_buf_heap_send_notify_msg.hpp"

DalDataWriterImpl::DalDataWriterImpl(DataWriter* fastdds_datawriter,
                                     DataWriterListenerImpl* listener)
{
    fastdds_datawriter_ = fastdds_datawriter;
    listener_ = listener;
}

DalDataWriterImpl::~DalDataWriterImpl()
{
    if (dbh_writer_)
        delete dbh_writer_;
}

DataWriter*& DalDataWriterImpl::FastddsDataWriter()
{
    return fastdds_datawriter_;
}

void DalDataWriterImpl::SetFastddsDataWriter(DataWriter* fastdds_datawriter)
{
    fastdds_datawriter_ = fastdds_datawriter;
}