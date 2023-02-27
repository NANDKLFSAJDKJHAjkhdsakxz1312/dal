/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#ifndef _HMW_DATAREADER_IMPL_HPP_
#define _HMW_DATAREADER_IMPL_HPP_

#include "hmw_fastdds/entity_impl.h"
#include "hmw_fastdds/ref_count.h"
#include "hmw_fastdds/DataReaderListenerImpl.hpp"

#include <fastdds/dds/subscriber/DataReader.hpp>

using namespace eprosima::fastdds::dds;

class HmwDataReaderImpl : public EntityImpl
{
public:
    explicit HmwDataReaderImpl(
        DataReader * fastdds_datareader,
        DataReaderListenerImpl * listener);

    ~HmwDataReaderImpl();

    DataReader *& fastddsDataReader();

private:
    DataReaderListenerImpl * listener_ = nullptr;
    DataReader * fastdds_datareader_ = nullptr;
};

#endif  // _HMW_DATAREADER_IMPL_HPP_
