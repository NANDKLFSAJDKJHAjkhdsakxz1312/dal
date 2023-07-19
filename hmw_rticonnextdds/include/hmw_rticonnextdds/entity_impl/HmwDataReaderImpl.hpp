/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
*/

#ifndef _HMW_RTICONNEXTDDS_HMW_DATAREADER_IMPL_HPP_
#define _HMW_RTICONNEXTDDS_HMW_DATAREADER_IMPL_HPP_

#include "ndds/ndds_cpp.h"
#include "hmw/status.h"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"
#include "hmw_rticonnextdds/listener_impl/DataReaderListenerImpl.hpp"

typedef struct DDS_SampleInfo DDS_SampleInfo;

class Rti_T_DataReader : public DDSDataReader
{
public:
    DDS_ReturnCode_t read_or_take_next_sample_impl(
        void* received_data, DDS_SampleInfo& sample_info, bool take);
};

class HmwDataReaderImpl
{
public:
    explicit HmwDataReaderImpl(Rti_T_DataReader *rti_reader, DataReaderListenerImpl* listener);
    ~HmwDataReaderImpl();

    Rti_T_DataReader *RtiDataReader();
    Rti_T_DataReader *RtiDataReaderCondition();

private:
    DataReaderListenerImpl* listener_ = nullptr;
    Rti_T_DataReader *rti_reader_ = nullptr;
};

#endif  // _HMW_RTICONNEXTDDS_HMW_DATAREADER_IMPL_HPP_
