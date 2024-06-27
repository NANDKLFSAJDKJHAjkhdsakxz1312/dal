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

#ifndef _DAL_FASTDDS_DBH_BEST_EFFORT_WRITER_HPP_
#define _DAL_FASTDDS_DBH_BEST_EFFORT_WRITER_HPP_

#include "dal_dmabufheap/entity/DalDbhWriter.hpp"

using namespace dal_dmabufheap;

class DalFastddsDbhBestEffortWriter : public DalDbhWriter
{
public:
    DalFastddsDbhBestEffortWriter();
    ~DalFastddsDbhBestEffortWriter();

    bool CreateDbhTopic() override;
    bool CreateDbhInfoWriter() override;
    bool CreateDbhSendNotifyWriter() override;
    bool CreateDbhRecvNotifyReader() override;
    bool WriteSendInfoMsg() override;
    bool WriteSendNotifyMsg() override;

    bool Write(void* msg) override;

    void SetWriteParams(void* params) override;
public:
    eprosima::fastrtps::rtps::WriteParams wparams_;

};

#endif  // _DAL_FASTDDS_DBH_BEST_EFFORT_WRITER_HPP_