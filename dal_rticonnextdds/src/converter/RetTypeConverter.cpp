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

#include "dal_rticonnextdds/converter/RetTypeConverter.hpp"

RetTypeConverter* RetTypeConverter::singleton_ = nullptr;

RetTypeConverter::RetTypeConverter() {}

RetTypeConverter* RetTypeConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new RetTypeConverter();
    }
    return singleton_;
}

dal_ret_t RetTypeConverter::ConvertRetFromRtiddsToDal(DDS_ReturnCode_t r_ret)
{
    if (DDS_RETCODE_OK == r_ret)
        return DAL_RETCODE_OK;
    if (DDS_RETCODE_ERROR == r_ret)
        return DAL_RETCODE_ERROR;
    if (DDS_RETCODE_UNSUPPORTED == r_ret)
        return DAL_RETCODE_UNSUPPORTED;
    if (DDS_RETCODE_BAD_PARAMETER == r_ret)
        return DAL_RETCODE_BAD_PARAMETER;
    if (DDS_RETCODE_PRECONDITION_NOT_MET == r_ret)
        return DAL_RETCODE_PRECONDITION_NOT_MET;
    if (DDS_RETCODE_OUT_OF_RESOURCES == r_ret)
        return DAL_RETCODE_OUT_OF_RESOURCES;
    if (DDS_RETCODE_NOT_ENABLED == r_ret)
        return DAL_RETCODE_NOT_ENABLED;
    if (DDS_RETCODE_IMMUTABLE_POLICY == r_ret)
        return DAL_RETCODE_IMMUTABLE_POLICY;
    if (DDS_RETCODE_INCONSISTENT_POLICY == r_ret)
        return DAL_RETCODE_INCONSISTENT_POLICY;
    if (DDS_RETCODE_ALREADY_DELETED == r_ret)
        return DAL_RETCODE_ALREADY_DELETED;
    if (DDS_RETCODE_TIMEOUT == r_ret)
        return DAL_RETCODE_TIMEOUT;
    if (DDS_RETCODE_NO_DATA == r_ret)
        return DAL_RETCODE_NO_DATA;
    if (DDS_RETCODE_ILLEGAL_OPERATION == r_ret)
        return DAL_RETCODE_ILLEGAL_OPERATION;
    return DAL_RETCODE_RESERVED;
}