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

#ifndef _DAL_DATAWRITER_IMPL_HPP_
#define _DAL_DATAWRITER_IMPL_HPP_

#include "dal_greenstonedds/utils/ReferenceCount.hpp"
#include "dal_greenstonedds/listener_impl/DataWriterListenerImpl.hpp"
#include <greenstoneDDS/dcps/pub/DataWriter.h>

class DalDataWriterImpl
{
public:
    explicit DalDataWriterImpl(dds::pub::DataWriter* gsdds_datawriter,
                               DataWriterListenerImpl* listener);
    ~DalDataWriterImpl();

    dds::pub::DataWriter*& GsddsDataWriter();

private:
    DataWriterListenerImpl* listener_ = nullptr;
    dds::pub::DataWriter* gsdds_datawriter_ = nullptr;
};

#endif  // _DAL_DATAWRITER_IMPL_HPP_
