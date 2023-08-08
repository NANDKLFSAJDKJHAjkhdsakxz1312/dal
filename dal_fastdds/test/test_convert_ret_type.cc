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

#include <gtest/gtest.h>
#include "dal_fastdds/converter/RetTypeConverter.hpp"

TEST(ret_type_convert, test_ret_type_convert)
{
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_OK),
              DAL_RETCODE_OK);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_ERROR),
              DAL_RETCODE_ERROR);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_UNSUPPORTED),
              DAL_RETCODE_UNSUPPORTED);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_BAD_PARAMETER),
              DAL_RETCODE_BAD_PARAMETER);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_PRECONDITION_NOT_MET),
              DAL_RETCODE_PRECONDITION_NOT_MET);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_OUT_OF_RESOURCES),
              DAL_RETCODE_OUT_OF_RESOURCES);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_NOT_ENABLED),
              DAL_RETCODE_NOT_ENABLED);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_IMMUTABLE_POLICY),
              DAL_RETCODE_IMMUTABLE_POLICY);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_INCONSISTENT_POLICY),
              DAL_RETCODE_INCONSISTENT_POLICY);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_ALREADY_DELETED),
              DAL_RETCODE_ALREADY_DELETED);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_TIMEOUT),
              DAL_RETCODE_TIMEOUT);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_NO_DATA),
              DAL_RETCODE_NO_DATA);
    EXPECT_EQ(RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(
                  ReturnCode_t::ReturnCodeValue::RETCODE_ILLEGAL_OPERATION),
              DAL_RETCODE_ILLEGAL_OPERATION);
}
