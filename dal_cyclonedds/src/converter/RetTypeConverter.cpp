/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_cyclonedds/converter/RetTypeConverter.hpp"

RetTypeConverter* RetTypeConverter::singleton_ = nullptr;

RetTypeConverter::RetTypeConverter() {}

RetTypeConverter* RetTypeConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new RetTypeConverter();
    }
    return singleton_;
}

dal_ret_t RetTypeConverter::ConvertRetFromCycloneddsToDal(int c_ret)
{
    if (DDS_RETCODE_OK == c_ret)
        return DAL_RETCODE_OK;
    if (DDS_RETCODE_ERROR == c_ret)
        return DAL_RETCODE_ERROR;
    if (DDS_RETCODE_UNSUPPORTED == c_ret)
        return DAL_RETCODE_UNSUPPORTED;
    if (DDS_RETCODE_BAD_PARAMETER == c_ret)
        return DAL_RETCODE_BAD_PARAMETER;
    if (DDS_RETCODE_PRECONDITION_NOT_MET == c_ret)
        return DAL_RETCODE_PRECONDITION_NOT_MET;
    if (DDS_RETCODE_OUT_OF_RESOURCES == c_ret)
        return DAL_RETCODE_OUT_OF_RESOURCES;
    if (DDS_RETCODE_NOT_ENABLED == c_ret)
        return DAL_RETCODE_NOT_ENABLED;
    if (DDS_RETCODE_IMMUTABLE_POLICY == c_ret)
        return DAL_RETCODE_IMMUTABLE_POLICY;
    if (DDS_RETCODE_INCONSISTENT_POLICY == c_ret)
        return DAL_RETCODE_INCONSISTENT_POLICY;
    if (DDS_RETCODE_ALREADY_DELETED == c_ret)
        return DAL_RETCODE_ALREADY_DELETED;
    if (DDS_RETCODE_TIMEOUT == c_ret)
        return DAL_RETCODE_TIMEOUT;
    if (DDS_RETCODE_NO_DATA == c_ret)
        return DAL_RETCODE_NO_DATA;
    if (DDS_RETCODE_ILLEGAL_OPERATION == c_ret)
        return DAL_RETCODE_ILLEGAL_OPERATION;
    return DAL_RETCODE_RESERVED;
}