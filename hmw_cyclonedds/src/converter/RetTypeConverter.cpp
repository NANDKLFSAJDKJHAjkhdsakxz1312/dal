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

#include "hmw_cyclonedds/converter/RetTypeConverter.hpp"

RetTypeConverter* RetTypeConverter::singleton_ = nullptr;

RetTypeConverter::RetTypeConverter() {}

RetTypeConverter* RetTypeConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new RetTypeConverter();
    }
    return singleton_;
}

hmw_ret_t RetTypeConverter::ConvertRetFromCycloneddsToHmw(int c_ret)
{
    if (DDS_RETCODE_OK == c_ret)
        return HMW_RETCODE_OK;
    if (DDS_RETCODE_ERROR == c_ret)
        return HMW_RETCODE_ERROR;
    if (DDS_RETCODE_UNSUPPORTED == c_ret)
        return HMW_RETCODE_UNSUPPORTED;
    if (DDS_RETCODE_BAD_PARAMETER == c_ret)
        return HMW_RETCODE_BAD_PARAMETER;
    if (DDS_RETCODE_PRECONDITION_NOT_MET == c_ret)
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    if (DDS_RETCODE_OUT_OF_RESOURCES == c_ret)
        return HMW_RETCODE_OUT_OF_RESOURCES;
    if (DDS_RETCODE_NOT_ENABLED == c_ret)
        return HMW_RETCODE_NOT_ENABLED;
    if (DDS_RETCODE_IMMUTABLE_POLICY == c_ret)
        return HMW_RETCODE_IMMUTABLE_POLICY;
    if (DDS_RETCODE_INCONSISTENT_POLICY == c_ret)
        return HMW_RETCODE_INCONSISTENT_POLICY;
    if (DDS_RETCODE_ALREADY_DELETED == c_ret)
        return HMW_RETCODE_ALREADY_DELETED;
    if (DDS_RETCODE_TIMEOUT == c_ret)
        return HMW_RETCODE_TIMEOUT;
    if (DDS_RETCODE_NO_DATA == c_ret)
        return HMW_RETCODE_NO_DATA;
    if (DDS_RETCODE_ILLEGAL_OPERATION == c_ret)
        return HMW_RETCODE_ILLEGAL_OPERATION;
    return HMW_RETCODE_RESERVED;
}