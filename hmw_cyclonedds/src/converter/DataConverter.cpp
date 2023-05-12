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

#include "hmw_cyclonedds/converter/DataConverter.hpp"
#include "hmw_message/HmwMessage.hpp"
#include "hmw_message/HmwVirtualMessage.hpp"

DataConverter* DataConverter::singleton_ = nullptr;

DataConverter::DataConverter() {}

DataConverter* DataConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new DataConverter();
    }
    return singleton_;
}

void DataConverter::ConvertDataFromHmwToCyclonedds(hmw_data data, void** msg)
{
    auto hmw_msg = reinterpret_cast<HmwMessage*>(data);
    auto hmw_virtual_msg = reinterpret_cast<HmwVirtualMessage*>(hmw_msg->data_impl_);
    *msg = hmw_virtual_msg->data_ptr_;
}

void DataConverter::ConvertDataFromCycloneddsToHmw(void** msg, hmw_data data)
{
    auto hmw_msg = reinterpret_cast<HmwMessage*>(data);
    auto hmw_virtual_msg = reinterpret_cast<HmwVirtualMessage*>(hmw_msg->data_impl_);
    *msg = hmw_virtual_msg->data_ptr_;
    *msg = hmw_virtual_msg->data_ptr_;
}
