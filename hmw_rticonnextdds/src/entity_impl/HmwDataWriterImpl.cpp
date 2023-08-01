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

#include "hmw_rticonnextdds/entity_impl/HmwDataWriterImpl.hpp"

DDS_ReturnCode_t Rti_T_DataWriter::write_untypedI_impl(const void* instance_data, 
    const DDS_InstanceHandle_t& handle)
{
    return write_untypedI(instance_data, handle);
}

HmwDataWriterImpl::HmwDataWriterImpl(Rti_T_DataWriter *rti_writer,
                                     DataWriterListenerImpl* listener)
{
    this->rti_writer_ = rti_writer;
    this->listener_ = listener;
    if (this->listener_)
        this->listener_->ref_count_.Increase();
}

HmwDataWriterImpl::~HmwDataWriterImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

Rti_T_DataWriter* HmwDataWriterImpl::RtiddsDataWriter()
{
    return this->rti_writer_;
}

