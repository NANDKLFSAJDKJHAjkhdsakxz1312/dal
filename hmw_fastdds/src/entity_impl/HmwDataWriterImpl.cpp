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

#include "hmw_fastdds/entity_impl/HmwDataWriterImpl.hpp"

HmwDataWriterImpl::HmwDataWriterImpl(DataWriter* fastdds_datawriter,
                                     DataWriterListenerImpl* listener)
{
    fastdds_datawriter_ = fastdds_datawriter;
    listener_ = listener;
    if (listener_)
        listener_->ref_count.Increase();
}

HmwDataWriterImpl::~HmwDataWriterImpl()
{
    if (listener_)
        listener_->ref_count.Decrease();
}

DataWriter*& HmwDataWriterImpl::fastddsDataWriter()
{
    return fastdds_datawriter_;
}