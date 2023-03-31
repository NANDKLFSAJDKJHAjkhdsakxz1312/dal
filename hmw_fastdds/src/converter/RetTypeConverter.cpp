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

#include "hmw_fastdds/converter/RetTypeConverter.hpp"

RetTypeConverter* RetTypeConverter::singleton_ = nullptr;

RetTypeConverter::RetTypeConverter() {}

RetTypeConverter* RetTypeConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new RetTypeConverter();
    }
    return singleton_;
}

hmw_ret_t RetTypeConverter::ConvertRetFromFastddsToHmw(ReturnCode_t f_ret)
{
    if (ReturnCode_t::ReturnCodeValue::RETCODE_OK == f_ret)
        return HMW_RETCODE_OK;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_ERROR == f_ret)
        return HMW_RETCODE_ERROR;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_UNSUPPORTED == f_ret)
        return HMW_RETCODE_UNSUPPORTED;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_BAD_PARAMETER == f_ret)
        return HMW_RETCODE_BAD_PARAMETER;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_PRECONDITION_NOT_MET == f_ret)
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_OUT_OF_RESOURCES == f_ret)
        return HMW_RETCODE_OUT_OF_RESOURCES;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_NOT_ENABLED == f_ret)
        return HMW_RETCODE_NOT_ENABLED;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_IMMUTABLE_POLICY == f_ret)
        return HMW_RETCODE_IMMUTABLE_POLICY;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_INCONSISTENT_POLICY == f_ret)
        return HMW_RETCODE_INCONSISTENT_POLICY;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_ALREADY_DELETED == f_ret)
        return HMW_RETCODE_ALREADY_DELETED;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_TIMEOUT == f_ret)
        return HMW_RETCODE_TIMEOUT;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_NO_DATA == f_ret)
        return HMW_RETCODE_NO_DATA;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_ILLEGAL_OPERATION == f_ret)
        return HMW_RETCODE_ILLEGAL_OPERATION;
    return HMW_RETCODE_RESERVED;
}