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

#include "hmw_greenstonedds/converter/RetTypeConverter.hpp"

RetTypeConverter* RetTypeConverter::singleton_ = nullptr;

RetTypeConverter::RetTypeConverter() {}

RetTypeConverter* RetTypeConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new RetTypeConverter();
    }
    return singleton_;
}

hmw_ret_t RetTypeConverter::ConvertRetFromGsddsToHmw(DDS::ReturnCode_t g_ret)
{
    if (DDS::RETCODE_OK == g_ret)
        return HMW_RETCODE_OK;
    if (DDS::RETCODE_ERROR == g_ret)
        return HMW_RETCODE_ERROR;
    if (DDS::RETCODE_UNSUPPORTED == g_ret)
        return HMW_RETCODE_UNSUPPORTED;
    if (DDS::RETCODE_BAD_PARAMETER == g_ret)
        return HMW_RETCODE_BAD_PARAMETER;
    if (DDS::RETCODE_PRECONDITION_NOT_MET == g_ret)
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    if (DDS::RETCODE_OUT_OF_RESOURCES == g_ret)
        return HMW_RETCODE_OUT_OF_RESOURCES;
    if (DDS::RETCODE_NOT_ENABLED == g_ret)
        return HMW_RETCODE_NOT_ENABLED;
    if (DDS::RETCODE_IMMUTABLE_POLICY == g_ret)
        return HMW_RETCODE_IMMUTABLE_POLICY;
    if (DDS::RETCODE_INCONSISTENT_POLICY == g_ret)
        return HMW_RETCODE_INCONSISTENT_POLICY;
    if (DDS::RETCODE_ALREADY_DELETED == g_ret)
        return HMW_RETCODE_ALREADY_DELETED;
    if (DDS::RETCODE_TIMEOUT == g_ret)
        return HMW_RETCODE_TIMEOUT;
    if (DDS::RETCODE_NO_DATA == g_ret)
        return HMW_RETCODE_NO_DATA;
    if (DDS::RETCODE_ILLEGAL_OPERATION == g_ret)
        return HMW_RETCODE_ILLEGAL_OPERATION;
    return HMW_RETCODE_RESERVED;
}