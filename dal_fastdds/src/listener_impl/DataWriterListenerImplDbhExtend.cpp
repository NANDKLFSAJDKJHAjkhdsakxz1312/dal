/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal/allocator.h"
#include "dal_fastdds/utils/EntityMappingManager.hpp"
#include "dal_fastdds/listener_impl/DataWriterListenerImplDbhExtend.hpp"

DataWriterListenerImplDbhExtend::DataWriterListenerImplDbhExtend(
    dal_datawriter_listener_callbacks_t callbacks, StatusMask& mask) : DataWriterListenerImpl(callbacks), mask_(mask)
{
    matched_reader_count_.store(0);
}

DataWriterListenerImplDbhExtend::~DataWriterListenerImplDbhExtend() {}

uint32_t DataWriterListenerImplDbhExtend::GetMatchedReaderCount()
{
    return matched_reader_count_.load();
}

void DataWriterListenerImplDbhExtend::on_publication_matched(DataWriter* writer,
                                                    const PublicationMatchedStatus& info)
{
    matched_reader_count_.store(info.current_count);
    std::cout << "[DataWriterListenerImplDbhExtend] cur_cnt = " << matched_reader_count_.load() << std::endl;

    if (!mask_.is_active(StatusMask::subscription_matched()))
        return;

    if (callbacks_.on_publication_matched == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingGetDataWriter(writer);
    if (!dal_writer) {
        dal_datawriter_t* dal_writer_tmp = dal_datawriter_allocate();
        dal_writer = EntityMappingGetOrAddDataWriter(writer, dal_writer_tmp);
        if (dal_writer_tmp != dal_writer) {
            dal_datawriter_free(dal_writer_tmp);
        }
    }

    dal_publication_matched_status_t dal_status;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromFastddsToDal(&info,
                                                                                    &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_publication_matched)(dal_writer, &dal_status, data);
}
