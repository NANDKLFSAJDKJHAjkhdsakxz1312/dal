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

#include "dal_rticonnextdds/entity_impl/DalDataWriterImpl.hpp"

DalDataWriterImpl::DalDataWriterImpl(DDS_DataWriter *rti_writer,
                                     DataWriterListenerImpl* listener)
{
    this->rti_writer_ = rti_writer;
    this->listener_ = listener;
    if (this->listener_)
        this->listener_->ref_count_.Increase();
}

DalDataWriterImpl::~DalDataWriterImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_DataWriter* DalDataWriterImpl::RtiddsDataWriter()
{
    return this->rti_writer_;
}

