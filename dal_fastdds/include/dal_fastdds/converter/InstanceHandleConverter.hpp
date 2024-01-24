/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_FASTDDS_INSTANCE_HANDLE_CONVERTER_HPP_
#define _DAL_FASTDDS_INSTANCE_HANDLE_CONVERTER_HPP_

#include "dal/ret_type.h"
#include "dal/instance_handle.h"
#include <fastdds/dds/common/InstanceHandle.hpp>

using namespace eprosima::fastdds::dds;

class InstanceHandleConverter
{
protected:
    InstanceHandleConverter();
    static InstanceHandleConverter* singleton_;

public:
    InstanceHandleConverter(InstanceHandleConverter& other) = delete;
    void operator=(const InstanceHandleConverter&) = delete;
    static InstanceHandleConverter* GetInstance();

    dal_ret_t ConvertInstanceHandleFromDalToFastdds(dal_instance_handle_t* d_ins,
                                                    InstanceHandle_t* f_ins);

    dal_ret_t ConvertInstanceHandleFromFastddsToDal(const InstanceHandle_t* f_ins,
                                                    dal_instance_handle_t* d_ins);
};

#endif  // _DAL_FASTDDS_INSTANCE_HANDLE_CONVERTER_HPP_