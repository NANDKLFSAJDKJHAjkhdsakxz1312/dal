/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef _DAL_FASTDDS_DATAREADER_LISTENER_IMPL_DBH_INFO_HPP_
#define _DAL_FASTDDS_DATAREADER_LISTENER_IMPL_DBH_INFO_HPP_

#include "dal_builtin/msg/dal_dma_buf_heap_info.hpp"
#include "dal_fastdds/dbh/DalDbhReader.hpp"
#include "dal_dmabufheap/DbhNotifyMsgDef.hpp"
#include <fastdds/dds/subscriber/DataReaderListener.hpp>
#include "dalidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "dal_fastrtps_cpp/type_support_common.hpp"

using namespace eprosima::fastdds::dds;
using namespace dal_dmabufheap;

class DataReaderListenerImplDbhInfo : public DataReaderListener
{
public:
    DataReaderListenerImplDbhInfo(const message_type_support_callbacks_t* ts_callbacks,
                                  DalDbhReader* dbh_reader);
    ~DataReaderListenerImplDbhInfo();

    void on_data_available(DataReader* reader) override;

private:
    dal_builtin::msg::DalDmaBufHeapInfo dbh_info_msg_;
    DalDbhReader* dbh_reader_ = nullptr;
    const message_type_support_callbacks_t* dbh_info_ts_callbacks_ = nullptr;
};

#endif  // _DAL_FASTDDS_DATAREADER_LISTENER_IMPL_DBH_INFO_HPP_