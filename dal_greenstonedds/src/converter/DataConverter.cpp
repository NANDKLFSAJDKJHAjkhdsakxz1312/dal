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

#include "dal_greenstonedds/converter/DataConverter.hpp"
#include "dal_message/DalMessage.hpp"
#include "dal_message/DalVirtualMessage.hpp"

DataConverter* DataConverter::singleton_ = nullptr;

DataConverter::DataConverter() {}

DataConverter* DataConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new DataConverter();
    }
    return singleton_;
}

void DataConverter::ConvertDataFromDalToGsdds(dal_data data, void** msg)
{
    auto dal_msg = reinterpret_cast<DalMessage*>(data);
    auto dal_virtual_msg = reinterpret_cast<DalVirtualMessage*>(dal_msg->data_impl_);
    *msg = dal_virtual_msg->data_ptr_;
}

void DataConverter::ConvertDataFromGsddsToDal(void** msg, dal_data data)
{
    auto dal_msg = reinterpret_cast<DalMessage*>(data);
    auto dal_virtual_msg = reinterpret_cast<DalVirtualMessage*>(dal_msg->data_impl_);
    *msg = dal_virtual_msg->data_ptr_;
}
