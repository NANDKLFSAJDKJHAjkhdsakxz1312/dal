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

#ifndef _HMW_RTICONNEXTDDS_HMW_DATAWRITER_IMPL_HPP_
#define _HMW_RTICONNEXTDDS_HMW_DATAWRITER_IMPL_HPP_

#include "ndds/ndds_c.h"
// #include "ndds/ndds_cpp.h"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"
#include "hmw_rticonnextdds/listener_impl/DataWriterListenerImpl.hpp"


class HmwDataWriterImpl
{
public:
    HmwDataWriterImpl() = delete;
    explicit HmwDataWriterImpl(DDS_DataWriter *rti_writer, DataWriterListenerImpl* listener);
    ~HmwDataWriterImpl();

    DDS_DataWriter *RtiddsDataWriter();
    

private:
    DataWriterListenerImpl* listener_ = nullptr;
    DDS_DataWriter *rti_writer_ = nullptr;
};

#endif  // _HMW_RTICONNEXTDDS_HMW_DATAWRITER_IMPL_HPP_
