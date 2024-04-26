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

#ifndef _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_
#define _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_

#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/listener_impl/DataReaderListenerImpl.hpp"
#include <fastdds/dds/subscriber/DataReader.hpp>

using namespace eprosima::fastdds::dds;

class DalDataReaderImpl
{
public:
    explicit DalDataReaderImpl(DataReader* fastdds_datareader, DataReaderListenerImpl* listener);
    ~DalDataReaderImpl();

    DataReader*& FastddsDataReader();

private:
    DataReaderListenerImpl* listener_ = nullptr;
    DataReader* fastdds_datareader_ = nullptr;
};

#endif  // _DAL_FASTDDS_DAL_DATAREADER_IMPL_HPP_
