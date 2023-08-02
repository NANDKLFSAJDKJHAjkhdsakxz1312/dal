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

#include "hmw_rticonnextdds/entity_impl/HmwDataReaderImpl.hpp"

HmwDataReaderImpl::HmwDataReaderImpl(DDS_DataReader *rit_reader,
                                     DataReaderListenerImpl* listener)
{
    this->rti_reader_ = rit_reader;
    this->listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

HmwDataReaderImpl::~HmwDataReaderImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

DDS_DataReader* HmwDataReaderImpl::RtiDataReader()
{
    return this->rti_reader_;
}
