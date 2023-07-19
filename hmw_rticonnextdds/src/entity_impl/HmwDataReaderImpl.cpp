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

DDS_ReturnCode_t Rti_T_DataReader::read_or_take_next_sample_impl(
    void* received_data, DDS_SampleInfo& sample_info, bool take)
{
	return read_or_take_next_sample_untypedI(received_data, sample_info, take);
}

HmwDataReaderImpl::HmwDataReaderImpl(Rti_T_DataReader *rit_reader,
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

Rti_T_DataReader* HmwDataReaderImpl::RtiDataReader()
{
    return this->rti_reader_;
}
