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

#ifndef _DAL_FASTDDS_DBH_CLIENT_HPP_
#define _DAL_FASTDDS_DBH_CLIENT_HPP_

#include "dal_dmabufheap/entity/DalDbhWriter.hpp"
#include "dal_dmabufheap/entity/DalDbhReader.hpp"

class DalDbhClient
{
public:
    DalDbhClient(){};
    virtual ~DalDbhClient()
    {
        if (nullptr != dbh_req_writer_) {
            delete dbh_req_writer_;
            dbh_req_writer_ = nullptr;
        }
        if (nullptr != dbh_resp_reader_) {
            delete dbh_resp_reader_;
            dbh_resp_reader_ = nullptr;
        }
    };

public:
    DalDbhWriter* dbh_req_writer_;
    DalDbhReader* dbh_resp_reader_;
};

#endif  // _DAL_FASTDDS_DBH_CLIENT_HPP_