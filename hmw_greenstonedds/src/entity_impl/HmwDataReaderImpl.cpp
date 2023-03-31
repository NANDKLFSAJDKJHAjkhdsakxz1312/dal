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

#include "hmw_greenstonedds/entity_impl/HmwDataReaderImpl.hpp"

using namespace DDS;
using namespace dds::sub;

HmwDataReaderImpl::HmwDataReaderImpl(dds::sub::DataReader* gsdds_datareader,
                                     DataReaderListenerImpl* listener)
{
    gsdds_datareader_ = gsdds_datareader;
    listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

HmwDataReaderImpl::~HmwDataReaderImpl()
{
    if (listener_)
        listener_->ref_count_.Decrease();
}

DataReader*& HmwDataReaderImpl::GsddsDataReader()
{
    return gsdds_datareader_;
}