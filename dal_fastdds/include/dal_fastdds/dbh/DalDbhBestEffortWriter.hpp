/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DBH_BEST_EFFORT_WRITER_HPP_
#define _DAL_FASTDDS_DBH_BEST_EFFORT_WRITER_HPP_

#include "dal_fastdds/dbh/DalDbhWriter.hpp"

class DalDbhBestEffortWriter : public DalDbhWriter
{
public:
    DalDbhBestEffortWriter();
    ~DalDbhBestEffortWriter();

    bool CreateDbhSendNotifyWriter() override;
    bool CreateDbhRecvNotifyReader() override;
    bool Write(void* msg) override;

private:
    bool WriteMsgToDbhBlock(void* msg);
    bool SendSendNotifyMsg();

private:
};

#endif  // _DAL_FASTDDS_DBH_BEST_EFFORT_WRITER_HPP_