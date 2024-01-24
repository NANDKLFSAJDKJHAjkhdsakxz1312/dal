/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/converter/RetTypeConverter.hpp"

RetTypeConverter* RetTypeConverter::singleton_ = nullptr;

RetTypeConverter::RetTypeConverter() {}

RetTypeConverter* RetTypeConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new RetTypeConverter();
    }
    return singleton_;
}

dal_ret_t RetTypeConverter::ConvertRetFromFastddsToDal(ReturnCode_t f_ret)
{
    if (ReturnCode_t::ReturnCodeValue::RETCODE_OK == f_ret)
        return DAL_RETCODE_OK;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_ERROR == f_ret)
        return DAL_RETCODE_ERROR;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_UNSUPPORTED == f_ret)
        return DAL_RETCODE_UNSUPPORTED;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_BAD_PARAMETER == f_ret)
        return DAL_RETCODE_BAD_PARAMETER;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_PRECONDITION_NOT_MET == f_ret)
        return DAL_RETCODE_PRECONDITION_NOT_MET;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_OUT_OF_RESOURCES == f_ret)
        return DAL_RETCODE_OUT_OF_RESOURCES;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_NOT_ENABLED == f_ret)
        return DAL_RETCODE_NOT_ENABLED;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_IMMUTABLE_POLICY == f_ret)
        return DAL_RETCODE_IMMUTABLE_POLICY;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_INCONSISTENT_POLICY == f_ret)
        return DAL_RETCODE_INCONSISTENT_POLICY;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_ALREADY_DELETED == f_ret)
        return DAL_RETCODE_ALREADY_DELETED;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_TIMEOUT == f_ret)
        return DAL_RETCODE_TIMEOUT;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_NO_DATA == f_ret)
        return DAL_RETCODE_NO_DATA;
    if (ReturnCode_t::ReturnCodeValue::RETCODE_ILLEGAL_OPERATION == f_ret)
        return DAL_RETCODE_ILLEGAL_OPERATION;
    return DAL_RETCODE_RESERVED;
}