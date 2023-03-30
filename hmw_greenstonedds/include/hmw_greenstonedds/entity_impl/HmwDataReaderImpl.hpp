/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#ifndef _HMW_DATAREADER_IMPL_HPP_
#define _HMW_DATAREADER_IMPL_HPP_

#include "hmw_greenstonedds/utils/ReferenceCount.hpp"
#include "hmw_greenstonedds/listener_impl/DataReaderListenerImpl.hpp"
#include <greenstoneDDS/dcps/sub/DataReader.h>

class HmwDataReaderImpl
{
public:
    explicit HmwDataReaderImpl(dds::sub::DataReader* gsdds_datareader,
                               DataReaderListenerImpl* listener);

    ~HmwDataReaderImpl();

    dds::sub::DataReader*& GsddsDataReader();

private:
    DataReaderListenerImpl* listener_ = nullptr;
    dds::sub::DataReader* gsdds_datareader_ = nullptr;
};

#endif  // _HMW_DATAREADER_IMPL_HPP_
