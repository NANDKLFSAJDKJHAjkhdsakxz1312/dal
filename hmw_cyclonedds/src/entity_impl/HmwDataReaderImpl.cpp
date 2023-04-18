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

#include "hmw_cyclonedds/entity_impl/HmwDataReaderImpl.hpp"

HmwDataReaderImpl::HmwDataReaderImpl(dds_entity_t cyclone_datareader,
                                     DataReaderListenerImpl* listener, 
                                     dds_entity_t readcondition)
{
    cyclone_datareader_ = cyclone_datareader;
    listener_ = listener;
    readcondition_ = readcondition;
    if (listener_)
        listener_->ref_count_.Increase();
}

HmwDataReaderImpl::~HmwDataReaderImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

dds_entity_t HmwDataReaderImpl::CycloneddsDataReader()
{
    return cyclone_datareader_;
}

dds_entity_t HmwDataReaderImpl::CycloneddsDataReaderCondition()
{
    return readcondition_;
}