/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_DBH_BEST_EFFORT_READER_HPP_
#define _DAL_FASTDDS_DBH_BEST_EFFORT_READER_HPP_

#include "dal_fastdds/dbh/DalDbhReader.hpp"

using namespace eprosima::fastdds::dds;

class DalDbhBestEffortReader : public DalDbhReader
{
public:
    DalDbhBestEffortReader();
    ~DalDbhBestEffortReader();
protected:
    bool CreateDbhSendNotifyReader() override;
    bool CreateDbhRecvNotifyWriter() override;
    bool SendDbhRecvNotifyMsg() override;
    void SetDbhRecvNotifyMsg() override;
};

#endif  // _DAL_FASTDDS_DBH_BEST_EFFORT_READER_HPP_