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

#include "hmw_cyclonedds/converter/WriteParamsConverter.hpp"
#include "hmw_cyclonedds/converter/GuidConverter.hpp"

WriteParamsConverter* WriteParamsConverter::singleton_ = nullptr;

WriteParamsConverter::WriteParamsConverter() {}

WriteParamsConverter* WriteParamsConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new WriteParamsConverter();
    }
    return singleton_;
}

void WriteParamsConverter::ConvertWriteParamsFromHmwToCyclonedds(hmw_write_params_t* h_params,
                                                              void* c_params)
{

}

void WriteParamsConverter::ConvertWriteParamsFromCycloneddsToHmw(void* c_params,
                                                              hmw_write_params_t* h_params)
{

}
